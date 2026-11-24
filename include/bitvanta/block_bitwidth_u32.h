#ifndef BITVANTA_API_BLOCK_BITWIDTH_U32_H
#define BITVANTA_API_BLOCK_BITWIDTH_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
bool bitvanta_block_bitwidth_u32(const uint32_t *values,size_t count,uint8_t *width);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_BLOCK_BITWIDTH_U32_H */
