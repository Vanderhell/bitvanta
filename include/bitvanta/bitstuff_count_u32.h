#ifndef BITVANTA_API_BITSTUFF_COUNT_U32_H
#define BITVANTA_API_BITSTUFF_COUNT_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool bitvanta_bitstuff_count_u32(const uint8_t *data, size_t bit_length,
                           uint32_t *inserted_count);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_BITSTUFF_COUNT_U32_H */
