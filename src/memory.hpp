#pragma once
#include <cstdint>
#include <vector>
#include <stdexcept>

class Memory {
public:
    static constexpr uint32_t CAPACITY = 1024 * 1024;

    Memory();

    uint8_t  rb(uint32_t a) const;
    uint16_t rh(uint32_t a) const;
    uint32_t rw(uint32_t a) const;

    void wb(uint32_t a, uint8_t  v);
    void wh(uint32_t a, uint16_t v);
    void ww(uint32_t a, uint32_t v);

    void copy_in(const uint8_t* src, uint32_t len);

private:
    std::vector<uint8_t> bytes;

    void guard(uint32_t a, uint32_t n) const;
};
