#include "cache.hpp"

void cache::update_bp_lru(uint32_t index, size_t way) {
    if(is_lru) {
        sets[index].lru[way] = 0;
        for(size_t i = 0; i < CACHE_WAY; i++) {
            if(way != i)
                sets[index].lru[i]++;
        }
    } else if(is_bplru) {
        sets[index].bplru[way] = 1;
        bool all_marked = true;
        for(int i = 0; i < CACHE_WAY; i++)
            all_marked &= sets[index].bplru[i];
        if(all_marked) {
            for(int i = 0; i < CACHE_WAY; i++)
                sets[index].bplru[i] = 0;
            sets[index].bplru[way] = 1; 
        }
    }
}

size_t cache::last_updated_way(uint32_t index) {
    size_t way = 0;
    if(is_lru) {
        for(uint32_t i = 0; i < CACHE_WAY; i++) {
            if(sets[index].lru[way] < sets[index].lru[i])
                way = i;
        }
    } else if(is_bplru) {
        for(; way < CACHE_WAY; way++)
            if(sets[index].bplru[way] == 0)
                break;
    }
    return way;
}

void cache::clear_cache_line(memory& RAM, uint32_t addr, size_t way) {
    uint32_t index  = (addr >> CACHE_OFFSET_LEN) & ((1 << CACHE_INDEX_LEN) - 1);
    
    if(sets[index].ways[way].valid) {
        uint32_t st_addr = (sets[index].ways[way].tag << (CACHE_INDEX_LEN + CACHE_OFFSET_LEN)) | 
                           (index << CACHE_OFFSET_LEN);
        if(st_addr + CACHE_LINE_SIZE > MEMORY_SIZE)
            return;
        if(sets[index].ways[way].dirty) {
            for(size_t i = 0; i < CACHE_LINE_SIZE; i++) {
                RAM.mem[st_addr + i] = sets[index].ways[way].data[i];
            }
        }
    }

    sets[index].ways[way].valid = false;
    sets[index].ways[way].dirty = false;
}

void cache::sync_cache_line(memory& RAM, uint32_t addr, size_t way) {
    uint32_t tag    = addr >> (CACHE_INDEX_LEN + CACHE_OFFSET_LEN);
    uint32_t index  = (addr >> CACHE_OFFSET_LEN) & ((1 << CACHE_INDEX_LEN) - 1);

    uint32_t st_addr = addr & ~((1 << CACHE_OFFSET_LEN) - 1);
    
    if(st_addr + CACHE_LINE_SIZE > MEMORY_SIZE)
        return;
    for(size_t i = 0; i < CACHE_LINE_SIZE; i++) {
        sets[index].ways[way].data[i] = RAM.mem[st_addr + i];
    }

    sets[index].ways[way].tag = tag;
    sets[index].ways[way].valid = true;
    sets[index].ways[way].dirty = false;
    
    update_bp_lru(index, way);
}

void cache::write_to_cache_line(uint32_t addr, size_t way, size_t size, uint32_t value) {
    uint32_t tag    = addr >> (CACHE_INDEX_LEN + CACHE_OFFSET_LEN);
    uint32_t index  = (addr >> CACHE_OFFSET_LEN) & ((1 << CACHE_INDEX_LEN) - 1);
    uint32_t offset = addr & ((1 << CACHE_OFFSET_LEN) - 1);

    if (offset + size > CACHE_LINE_SIZE) return;

    for(uint32_t i = 0; i < size; i++) {
        sets[index].ways[way].data[offset + i] = (value >> (8 * i)) & 0xFF;
    }

    sets[index].ways[way].tag = tag;
    sets[index].ways[way].dirty = (sets[index].ways[way].valid == true);
    sets[index].ways[way].valid = true;

    update_bp_lru(index, way);
}

uint32_t cache::read_cache_line(uint32_t index, size_t way, uint32_t offset, int32_t size) {
    if (!sets[index].ways[way].valid) return 0;
    
    if (offset + size > CACHE_LINE_SIZE) return 0;

    uint32_t result = 0;
    for (uint32_t i = 0; i < size; i++) {
        result |= (uint32_t)sets[index].ways[way].data[offset + i] << (8 * i);
    }
    return result;
}

uint32_t cache::read(memory& RAM, uint32_t addr, uint32_t size, bool is_instr) {
    uint32_t tag    = addr >> (CACHE_INDEX_LEN + CACHE_OFFSET_LEN);
    uint32_t index  = (addr >> CACHE_OFFSET_LEN) & ((1 << CACHE_INDEX_LEN) - 1);
    uint32_t offset = addr & ((1 << CACHE_OFFSET_LEN) - 1);

    size_t way = 0;
    while(way < CACHE_WAY) {
        if(sets[index].ways[way].valid && sets[index].ways[way].tag == tag)
            break;
        way++;
    }

    if(way < CACHE_WAY) {
        if(is_instr) {
            instr_hits++;
            instr_access++;
        } else {
            data_hits++;
            data_access++;
        }

        update_bp_lru(index, way);
    } else {
        way = last_updated_way(index);

        if(is_instr) instr_access++;
        else data_access++;
        clear_cache_line(RAM, addr, way);
        sync_cache_line(RAM, addr, way);
    }

    return read_cache_line(index, way, offset, size);
}

void cache::write(memory& RAM, uint32_t addr, uint32_t size, uint32_t value) {
    uint32_t tag    = addr >> (CACHE_INDEX_LEN + CACHE_OFFSET_LEN);
    uint32_t index  = (addr >> CACHE_OFFSET_LEN) & ((1 << CACHE_INDEX_LEN) - 1);
    
    data_access++;

    size_t way = 0;
    for(; way < CACHE_WAY; way++) {
        if(sets[index].ways[way].valid && sets[index].ways[way].tag == tag)
            break;
    }

    if(way < CACHE_WAY) {
        data_hits++;

        write_to_cache_line(addr, way, size, value);
        sets[index].ways[way].dirty = true;
    } else {
        way = last_updated_way(index);

        if(sets[index].ways[way].valid)
            clear_cache_line(RAM, addr, way);
        
        sync_cache_line(RAM, addr, way);
        write_to_cache_line(addr, way, size, value);
        
        sets[index].ways[way].dirty = true;
    }
}