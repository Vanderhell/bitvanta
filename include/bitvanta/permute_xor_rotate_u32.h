#ifndef BITVANTA_API_PERMUTE_XOR_ROTATE_U32_H
#define BITVANTA_API_PERMUTE_XOR_ROTATE_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Apply x ^ rotl32(x, rotation_a) ^ rotl32(x, rotation_b).
 * Rotation values are reduced modulo 32; this map is always bijective. */
uint32_t bitvanta_permute_xor_rotate_u32(uint32_t value, uint8_t rotation_a, uint8_t rotation_b);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_PERMUTE_XOR_ROTATE_U32_H */
