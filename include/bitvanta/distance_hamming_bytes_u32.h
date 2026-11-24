#ifndef BITVANTA_API_DISTANCE_HAMMING_BYTES_U32_H
#define BITVANTA_API_DISTANCE_HAMMING_BYTES_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Count unequal byte positions in two equal-length byte strings. A nonzero
 * length requires both inputs; out is always required. Failure preserves *out. */
bool bitvanta_distance_hamming_bytes_u32(const uint8_t *a, const uint8_t *b,
                                   uint32_t length, uint32_t *out);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_DISTANCE_HAMMING_BYTES_U32_H */
