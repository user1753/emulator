#ifndef MEMORY_HPP
#define MEMORY_HPP

#include "constants.hpp"

struct memory {
    uint8_t mem[MEMORY_SIZE] = {};

    bool write_to_memory(uint32_t addr, uint32_t size, uint32_t value);
    uint32_t read_memory(uint32_t addr, uint32_t size);
};
#endif