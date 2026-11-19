#ifndef RM_BITSET_FIND_FIRST_ONE_U32_H
#define RM_BITSET_FIND_FIRST_ONE_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Find least-indexed set bit. False for null output or zero word. */
bool pc_bitset_find_first_one_u32(uint32_t word, uint32_t *index);
#endif
