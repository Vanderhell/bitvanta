#ifndef RM_BITSTUFF_REMOVE_COUNT_U32_H
#define RM_BITSTUFF_REMOVE_COUNT_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_bitstuff_remove_count_u32(const uint8_t *data, size_t bit_length,
                                   uint32_t *removed_count);
#endif
