#ifndef RM_BITSET_FIND_FIRST_ZERO_U32_H
#define RM_BITSET_FIND_FIRST_ZERO_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Find the least-indexed zero bit. False for null output or all-one word. */
bool pc_bitset_find_first_zero_u32(uint32_t word, uint32_t *index);
#endif
