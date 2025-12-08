#ifndef MEMORY_HPP
#define MEMORY_HPP

#include "constants.hpp"
#include <vector>

struct memory {
    std::vector<uint8_t> mem;

    memory() : mem(std::vector<uint8_t>(MEMORY_SIZE, 0)) {}

    bool write_to_memory(uint32_t addr, uint32_t size, uint32_t value);
    uint32_t read_memory(uint32_t addr, uint32_t size);
};
#endif