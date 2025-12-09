#ifndef MEMORY_HPP
#define MEMORY_HPP

#include "constants.hpp"
#include <vector>

struct memory {
    std::vector<uint8_t> mem;

    memory() : mem(std::vector<uint8_t>(MEMORY_SIZE, 0)) {}
};
#endif