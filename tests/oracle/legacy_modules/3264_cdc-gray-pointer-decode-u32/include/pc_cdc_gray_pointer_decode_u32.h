#ifndef RM_CDC_GRAY_POINTER_DECODE_U32_H
#define RM_CDC_GRAY_POINTER_DECODE_U32_H

#include <stdint.h>

/* Decode a uint32 reflected Gray value to binary. This does not perform CDC
 * synchronization or validate how the Gray value was produced. */
uint32_t pc_cdc_gray_pointer_decode_u32(uint32_t gray_pointer);

#endif
