#ifndef BITVANTA_API_BITSET_FIND_FIRST_ONE_U32_H
#define BITVANTA_API_BITSET_FIND_FIRST_ONE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Find least-indexed set bit. False for null output or zero word. */
bool bitvanta_bitset_find_first_one_u32(uint32_t word, uint32_t *index);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_BITSET_FIND_FIRST_ONE_U32_H */
