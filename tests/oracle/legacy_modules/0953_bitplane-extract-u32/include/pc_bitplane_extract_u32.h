/* Provisional declaration generated from candidate source; review before release. */
#ifndef PC_COLLECTION2_BITPLANE_EXTRACT_U32_H
#define PC_COLLECTION2_BITPLANE_EXTRACT_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_bitplane_extract_u32(const uint32_t words[32], uint8_t plane,
                             uint32_t *plane_bits);
#endif
