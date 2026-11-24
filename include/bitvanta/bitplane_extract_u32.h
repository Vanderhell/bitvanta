#ifndef BITVANTA_API_BITPLANE_EXTRACT_U32_H
#define BITVANTA_API_BITPLANE_EXTRACT_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool bitvanta_bitplane_extract_u32(const uint32_t words[32], uint8_t plane,
                             uint32_t *plane_bits);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_BITPLANE_EXTRACT_U32_H */
