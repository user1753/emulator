#ifndef CACHE_HPP
#define CACHE_HPP

#include "constants.hpp"
#include "memory.hpp"

struct cache_line {
    bool valid;
    bool dirty;
    uint32_t tag;
    std::vector<uint8_t> data;

    cache_line() : valid(false), dirty(false), tag(0), data(std::vector<uint8_t>(CACHE_LINE_SIZE, 0)) {}
};

struct cache_set {
    std::vector<cache_line> ways;
    std::vector<uint32_t> lru;
    std::vector<uint8_t> bplru;

    cache_set() : ways(std::vector<cache_line>(CACHE_WAY)), lru(std::vector<uint32_t>(CACHE_WAY, 0)), bplru(std::vector<uint8_t>(CACHE_WAY, 0)) {}
};

struct cache {
    bool is_lru;
    bool is_bplru;

    std::vector<cache_set> sets = std::vector<cache_set>(CACHE_SET_COUNT);
    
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
    uint32_t read_cache_line(uint32_t index, size_t way, uint32_t offset, int32_t size);
    uint32_t read(memory& RAM, uint32_t addr, uint32_t size, bool is_instr);
    size_t last_updated_way(uint32_t index);
    void update_bp_lru(uint32_t index, size_t way);
    void write(memory& RAM, uint32_t addr, uint32_t size, uint32_t value);
};

#endif