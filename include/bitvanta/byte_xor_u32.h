#ifndef BITVANTA_API_BYTE_XOR_U32_H
#define BITVANTA_API_BYTE_XOR_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* XOR the four octets of one uint32 value. */
uint8_t bitvanta_byte_xor_u32(uint32_t value);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_BYTE_XOR_U32_H */
