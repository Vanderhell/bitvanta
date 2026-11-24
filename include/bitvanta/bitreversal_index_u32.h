#ifndef BITVANTA_API_BITREVERSAL_INDEX_U32_H
#define BITVANTA_API_BITREVERSAL_INDEX_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Reverse the low width bits of index. Requires width <= 32 and index < 2^width. */
bool bitvanta_bitreversal_index_u32(uint32_t index, uint8_t width, uint32_t *reversed);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_BITREVERSAL_INDEX_U32_H */
