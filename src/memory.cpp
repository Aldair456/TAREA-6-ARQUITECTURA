#include "memory.hpp"
#include <cstring>

Memory::Memory() : bytes(CAPACITY, 0) {}

void Memory::guard(uint32_t a, uint32_t n) const {
    if ((uint64_t)a + n > CAPACITY)
        throw std::out_of_range("fuera de memoria en 0x" + std::to_string(a));
}

uint8_t Memory::rb(uint32_t a) const {
    guard(a, 1);
    return bytes[a];
}

uint16_t Memory::rh(uint32_t a) const {
    guard(a, 2);
    uint16_t v = 0;
    for (int i = 0; i < 2; i++)
        v |= (uint16_t)bytes[a + i] << (8 * i);
    return v;
}

uint32_t Memory::rw(uint32_t a) const {
    guard(a, 4);
    uint32_t v = 0;
    for (int i = 0; i < 4; i++)
        v |= (uint32_t)bytes[a + i] << (8 * i);
    return v;
}

void Memory::wb(uint32_t a, uint8_t v) {
    guard(a, 1);
    bytes[a] = v;
}

void Memory::wh(uint32_t a, uint16_t v) {
    guard(a, 2);
    for (int i = 0; i < 2; i++)
        bytes[a + i] = (v >> (8 * i)) & 0xFF;
}

void Memory::ww(uint32_t a, uint32_t v) {
    guard(a, 4);
    for (int i = 0; i < 4; i++)
        bytes[a + i] = (v >> (8 * i)) & 0xFF;
}

void Memory::copy_in(const uint8_t* src, uint32_t len) {
    if (len > CAPACITY)
        throw std::out_of_range("el binario no entra en memoria");
    std::memcpy(bytes.data(), src, len);
}
