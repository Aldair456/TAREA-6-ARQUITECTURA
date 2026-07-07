#include "decode.hpp"

namespace {

uint32_t field(uint32_t w, int lo, int hi) {
    int width = hi - lo + 1;
    return (w >> lo) & ((1u << width) - 1);
}

int32_t imm_i(uint32_t w) { return sext(field(w, 20, 31), 12); }

int32_t imm_s(uint32_t w) {
    uint32_t v = (field(w, 25, 31) << 5) | field(w, 7, 11);
    return sext(v, 12);
}

int32_t imm_b(uint32_t w) {
    uint32_t v = (field(w, 31, 31) << 12)
               | (field(w, 7, 7)   << 11)
               | (field(w, 25, 30) << 5)
               | (field(w, 8, 11)  << 1);
    return sext(v, 13);
}

int32_t imm_u(uint32_t w) {
    return (int32_t)(w & 0xFFFFF000u);
}

int32_t imm_j(uint32_t w) {
    uint32_t v = (field(w, 31, 31) << 20)
               | (field(w, 12, 19) << 12)
               | (field(w, 20, 20) << 11)
               | (field(w, 21, 30) << 1);
    return sext(v, 21);
}

InstFormat guess_format(uint32_t op) {
    if (op == 0x33) return InstFormat::R;
    if (op == 0x03 || op == 0x13 || op == 0x67 || op == 0x73) return InstFormat::I;
    if (op == 0x23) return InstFormat::S;
    if (op == 0x63) return InstFormat::B;
    if (op == 0x17 || op == 0x37) return InstFormat::U;
    if (op == 0x6F) return InstFormat::J;
    return InstFormat::Bad;
}

} // namespace

DecodedInst parse_instruction(uint32_t word) {
    DecodedInst d{};
    d.word = word;
    d.op   = field(word, 0, 6);
    d.rd   = field(word, 7, 11);
    d.f3   = field(word, 12, 14);
    d.rs1  = field(word, 15, 19);
    d.rs2  = field(word, 20, 24);
    d.f7   = field(word, 25, 31);
    d.fmt  = guess_format(d.op);

    switch (d.fmt) {
    case InstFormat::R:
        d.imm = 0;
        break;
    case InstFormat::I:
        d.imm = imm_i(word);
        break;
    case InstFormat::S:
        d.imm = imm_s(word);
        break;
    case InstFormat::B:
        d.imm = imm_b(word);
        break;
    case InstFormat::U:
        d.imm = imm_u(word);
        break;
    case InstFormat::J:
        d.imm = imm_j(word);
        break;
    default:
        d.imm = 0;
        break;
    }

    return d;
}
