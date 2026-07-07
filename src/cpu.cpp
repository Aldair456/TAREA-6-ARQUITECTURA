#include "cpu.hpp"
#include <fstream>
#include <vector>
#include <stdexcept>
#include <cstdio>

static const char* ABI[32] = {
    "zero","ra","sp","gp","tp","t0","t1","t2",
    "s0","s1","a0","a1","a2","a3","a4","a5",
    "a6","a7","s2","s3","s4","s5","s6","s7",
    "s8","s9","s10","s11","t3","t4","t5","t6"
};

CPU::CPU(Memory& ram) : program_counter(0), memory(ram), halt_flag(false) {
    wipe_state();
}

void CPU::wipe_state() {
    program_counter = 0;
    halt_flag = false;
    for (int i = 0; i < REG_COUNT; i++)
        x[i] = 0;
}

void CPU::write_reg(int idx, int32_t v) {
    if (idx > 0 && idx < REG_COUNT)
        x[idx] = v;
}

int32_t CPU::reg(int idx) const {
    if (idx < 0 || idx >= REG_COUNT)
        throw std::out_of_range("registro invalido");
    return x[idx];
}

void CPU::load_binary(const std::string& path) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in)
        throw std::runtime_error("no pude abrir: " + path);

    auto sz = in.tellg();
    in.seekg(0);

    std::vector<uint8_t> blob((size_t)sz);
    if (!in.read((char*)blob.data(), sz))
        throw std::runtime_error("error leyendo: " + path);

    memory.copy_in(blob.data(), (uint32_t)sz);
    wipe_state();

    printf("Cargados %zu bytes de '%s'\n", (size_t)sz, path.c_str());
}

void CPU::show_regs() const {
    printf("PC = 0x%08X\n", program_counter);
    for (int i = 0; i < REG_COUNT; i++)
        printf("  x%-2d (%4s) = 0x%08X  (%d)\n", i, ABI[i], (uint32_t)x[i], x[i]);
}
