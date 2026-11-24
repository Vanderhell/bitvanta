#ifndef BITVANTA_API_COMPARE_SWAP_U32_H
#define BITVANTA_API_COMPARE_SWAP_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool bitvanta_compare_swap_u32(uint32_t values[2]);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_COMPARE_SWAP_U32_H */
