#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <cstdio>
#include <cstdint>

const uint32_t MEMORY_SIZE      = 262144;
const uint32_t CACHE_LINE_SIZE  = 32;
const uint32_t CACHE_LINE_COUNT = 128;
const uint32_t CACHE_WAY        = 4;
const uint32_t CACHE_SET_COUNT  = 32;
const uint32_t ADDRESS_LEN      = 18;
const uint32_t CACHE_TAG_LEN    = 8;
const uint32_t CACHE_INDEX_LEN  = 5;
const uint32_t CACHE_OFFSET_LEN = 5;

#endif