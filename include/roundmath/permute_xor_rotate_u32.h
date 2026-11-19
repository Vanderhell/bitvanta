#ifndef RM_PERMUTE_XOR_ROTATE_U32_H
#define RM_PERMUTE_XOR_ROTATE_U32_H
#include <stdint.h>
/* Apply x ^ rotl32(x, rotation_a) ^ rotl32(x, rotation_b).
 * Rotation values are reduced modulo 32; this map is always bijective. */
uint32_t pc_permute_xor_rotate_u32(uint32_t value, uint8_t rotation_a, uint8_t rotation_b);
#endif
