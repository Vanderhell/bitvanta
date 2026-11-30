#ifndef RM_BITSTUFF_COUNT_U32_H
#define RM_BITSTUFF_COUNT_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_bitstuff_count_u32(const uint8_t *data, size_t bit_length,
                           uint32_t *inserted_count);
#endif
