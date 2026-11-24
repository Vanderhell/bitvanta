#ifndef BITVANTA_API_PERMUTATION_PARITY_U32_H
#define BITVANTA_API_PERMUTATION_PARITY_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return 0 for even and 1 for odd permutation of [0,length). Length is 1..32. */
bool bitvanta_permutation_parity_u32(const uint32_t *permutation, size_t length, uint8_t *parity);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_PERMUTATION_PARITY_U32_H */
