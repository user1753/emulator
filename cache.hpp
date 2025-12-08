#ifndef CACHE_HPP
#define CACHE_HPP

#include "constants.hpp"
#include "memory.hpp"

struct cache_line {
    bool valid;
    bool dirty;
    uint32_t tag;
    uint8_t data[CACHE_LINE_SIZE];
};

struct cache_set {
    cache_line ways[CACHE_WAY];
    uint32_t lru[CACHE_WAY];
    bool bplru[4];
};

struct cache {
    bool is_lru;
    bool is_bplru;

    cache_set sets[CACHE_SET_COUNT];
    
    uint64_t instr_hits   = 0;
    uint64_t instr_access = 0;
    uint64_t data_hits    = 0;
    uint64_t data_access  = 0;

    cache(bool lru) : is_lru(lru), is_bplru(!lru) {
        for (int i = 0; i < CACHE_SET_COUNT; i++) {
            for (int j = 0; j < CACHE_WAY; j++) {
                sets[i].ways[j].valid = false;
                sets[i].ways[j].dirty = false;
                sets[i].ways[j].tag = 0;
                sets[i].lru[j] = j;
            }
            for(int j = 0; j < CACHE_WAY; j++) {
                sets[i].bplru[j] = 0;
            }
        }
    }

    void clear_cache_line(memory& RAM, uint32_t addr, size_t way);
    void sync_cache_line(memory& RAM, uint32_t addr, size_t way);
    void write_to_cache_line(uint32_t addr, size_t way, size_t size, uint32_t value);
    int32_t read_cache_line(uint32_t index, size_t way, uint32_t offset, int32_t size);
    int32_t read(memory& RAM, uint32_t addr, uint32_t size, bool is_instr);
    size_t last_updated_way(uint32_t index);
    void update_p_lru(uint32_t index, size_t way);
    void write(memory& RAM, uint32_t addr, uint32_t size, uint32_t value);
};

#endif