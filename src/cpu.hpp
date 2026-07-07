#pragma once
#include <cstdint>
#include <string>
#include "memory.hpp"

class CPU {
public:
    static constexpr int REG_COUNT = 32;

    explicit CPU(Memory& ram);

    void load_binary(const std::string& path);
    bool step();

    uint32_t pc() const { return program_counter; }
    int32_t  reg(int idx) const;
    bool     stopped() const { return halt_flag; }
    Memory&  ram() { return memory; }

    void show_regs() const;

private:
    uint32_t program_counter;
    int32_t  x[REG_COUNT];
    Memory&  memory;
    bool     halt_flag;

    void write_reg(int idx, int32_t v);
    void wipe_state();
};
