#ifndef BITVANTA_API_CDC_GRAY_POINTER_DECODE_U32_H
#define BITVANTA_API_CDC_GRAY_POINTER_DECODE_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Decode a uint32 reflected Gray value to binary. This does not perform CDC
 * synchronization or validate how the Gray value was produced. */
uint32_t bitvanta_cdc_gray_pointer_decode_u32(uint32_t gray_pointer);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_CDC_GRAY_POINTER_DECODE_U32_H */
