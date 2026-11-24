#ifndef BITVANTA_API_CDC_GRAY_POINTER_ENCODE_U32_H
#define BITVANTA_API_CDC_GRAY_POINTER_ENCODE_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Encode a uint32 binary pointer as reflected Gray code. This transform alone
 * does not perform clock-domain synchronization or make arbitrary sequences
 * lossless; successive source pointer values must differ by +/-1. */
uint32_t bitvanta_cdc_gray_pointer_encode_u32(uint32_t binary_pointer);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_CDC_GRAY_POINTER_ENCODE_U32_H */
