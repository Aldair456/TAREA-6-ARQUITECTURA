#pragma once
#include <cstdint>

enum class InstFormat { R, I, S, B, U, J, Bad };

struct DecodedInst {
    uint32_t word;
    uint32_t op;
    uint32_t rd, rs1, rs2;
    uint32_t f3, f7;
    int32_t  imm;
    InstFormat fmt;
};

DecodedInst parse_instruction(uint32_t word);

inline int32_t sext(uint32_t v, int nbits) {
    int s = 32 - nbits;
    return (int32_t)(v << s) >> s;
}
