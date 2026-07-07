#include "cpu.hpp"
#include "decode.hpp"
#include <cstdio>
#include <stdexcept>
#include <string>

namespace {

enum Op : uint32_t {
    OP_R = 0x33, OP_I = 0x13, OP_LD = 0x03, OP_ST = 0x23,
    OP_BR = 0x63, OP_LUI = 0x37, OP_AUIPC = 0x17,
    OP_JAL = 0x6F, OP_JALR = 0x67, OP_SYS = 0x73, OP_FENCE = 0x0F
};

int32_t alu_r(const DecodedInst& d, int32_t a, int32_t b) {
    uint32_t sh = (uint32_t)b & 0x1F;
    switch (d.f3) {
    case 0: return (d.f7 == 0x20) ? a - b : a + b;
    case 1: return a << sh;
    case 2: return (a < b) ? 1 : 0;
    case 3: return ((uint32_t)a < (uint32_t)b) ? 1 : 0;
    case 4: return a ^ b;
    case 5:
        if (d.f7 == 0x20) return a >> sh;
        return (int32_t)((uint32_t)a >> sh);
    case 6: return a | b;
    case 7: return a & b;
    default: throw std::runtime_error("funct3 r-type raro");
    }
}

int32_t alu_i(const DecodedInst& d, int32_t a, int32_t imm) {
    uint32_t sh = (uint32_t)imm & 0x1F;
    switch (d.f3) {
    case 0: return a + imm;
    case 1: return a << sh;
    case 2: return (a < imm) ? 1 : 0;
    case 3: return ((uint32_t)a < (uint32_t)imm) ? 1 : 0;
    case 4: return a ^ imm;
    case 5:
        if (d.f7 == 0x20) return a >> sh;
        return (int32_t)((uint32_t)a >> sh);
    case 6: return a | imm;
    case 7: return a & imm;
    default: throw std::runtime_error("funct3 i-type raro");
    }
}

int32_t do_load(Memory& mem, uint32_t addr, uint32_t f3) {
    switch (f3) {
    case 0: return sext(mem.rb(addr), 8);
    case 1: return sext(mem.rh(addr), 16);
    case 2: return (int32_t)mem.rw(addr);
    case 4: return (int32_t)(uint32_t)mem.rb(addr);
    case 5: return (int32_t)(uint32_t)mem.rh(addr);
    default: throw std::runtime_error("load desconocido");
    }
}

void do_store(Memory& mem, uint32_t addr, int32_t val, uint32_t f3) {
    switch (f3) {
    case 0: mem.wb(addr, (uint8_t)val); break;
    case 1: mem.wh(addr, (uint16_t)val); break;
    case 2: mem.ww(addr, (uint32_t)val); break;
    default: throw std::runtime_error("store desconocido");
    }
}

bool branch_taken(uint32_t f3, int32_t a, int32_t b) {
    switch (f3) {
    case 0: return a == b;
    case 1: return a != b;
    case 4: return a < b;
    case 5: return a >= b;
    case 6: return (uint32_t)a < (uint32_t)b;
    case 7: return (uint32_t)a >= (uint32_t)b;
    default: throw std::runtime_error("branch desconocido");
    }
}

} // namespace

bool CPU::step() {
    if (halt_flag)
        return false;

    uint32_t here = program_counter;
    DecodedInst ins = parse_instruction(memory.rw(here));

    int32_t v1 = reg(ins.rs1);
    int32_t v2 = reg(ins.rs2);
    uint32_t next = here + 4;
    bool keep_going = true;

    try {
        switch (ins.op) {
        case OP_R:
            write_reg(ins.rd, alu_r(ins, v1, v2));
            break;

        case OP_I:
            write_reg(ins.rd, alu_i(ins, v1, ins.imm));
            break;

        case OP_LD: {
            uint32_t addr = (uint32_t)(v1 + ins.imm);
            write_reg(ins.rd, do_load(memory, addr, ins.f3));
            break;
        }

        case OP_ST:
            do_store(memory, (uint32_t)(v1 + ins.imm), v2, ins.f3);
            break;

        case OP_BR:
            if (branch_taken(ins.f3, v1, v2))
                next = here + (uint32_t)ins.imm;
            break;

        case OP_LUI:
            write_reg(ins.rd, ins.imm);
            break;

        case OP_AUIPC:
            write_reg(ins.rd, (int32_t)(here + (uint32_t)ins.imm));
            break;

        case OP_JAL:
            write_reg(ins.rd, (int32_t)(here + 4));
            next = here + (uint32_t)ins.imm;
            break;

        case OP_JALR:
            write_reg(ins.rd, (int32_t)(here + 4));
            next = (uint32_t)(v1 + ins.imm) & ~1u;
            break;

        case OP_FENCE:
            break;

        case OP_SYS:
            if (ins.imm == 0)
                printf("[ECALL] a7=%d\n", reg(17));
            else
                printf("[EBREAK] at PC=0x%08X\n", here);
            halt_flag = true;
            keep_going = false;
            break;

        default:
            throw std::runtime_error(
                "opcode raro 0x" + std::to_string(ins.word) +
                " @ PC=0x" + std::to_string(here));
        }
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string(e.what()) + " @ PC=0x" + std::to_string(here));
    }

    if (keep_going)
        program_counter = next;

    return keep_going;
}
