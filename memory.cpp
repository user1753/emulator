#include "memory.hpp"

uint32_t memory::read_memory(uint32_t addr, uint32_t size) {
    if(addr >= MEMORY_SIZE || addr + size > MEMORY_SIZE) return 0;

    uint32_t result = 0;
    for (uint32_t i = 0; i < size; i++) {
        result |= (uint32_t)mem[addr + i] << (8 * i);
    }
    return result;
}

bool memory::write_to_memory(uint32_t addr, uint32_t size, uint32_t value) {
    if (addr >= MEMORY_SIZE || addr + size > MEMORY_SIZE) return false;
    
    for(uint32_t i = 0; i < size; i++) {
        mem[addr + i] = (value >> (8 * i)) & 0xFF;
    }

    return true;
}