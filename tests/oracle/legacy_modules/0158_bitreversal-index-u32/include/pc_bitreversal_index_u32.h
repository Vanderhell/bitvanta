#ifndef RM_BITREVERSAL_INDEX_U32_H
#define RM_BITREVERSAL_INDEX_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Reverse the low width bits of index. Requires width <= 32 and index < 2^width. */
bool pc_bitreversal_index_u32(uint32_t index, uint8_t width, uint32_t *reversed);
#endif
