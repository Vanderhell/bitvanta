#ifndef RM_PERMUTATION_PARITY_U32_H
#define RM_PERMUTATION_PARITY_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Return 0 for even and 1 for odd permutation of [0,length). Length is 1..32. */
bool pc_permutation_parity_u32(const uint32_t *permutation, size_t length, uint8_t *parity);
#endif
