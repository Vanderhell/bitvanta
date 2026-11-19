#ifndef RM_CDC_GRAY_POINTER_ENCODE_U32_H
#define RM_CDC_GRAY_POINTER_ENCODE_U32_H

#include <stdint.h>

/* Encode a uint32 binary pointer as reflected Gray code. This transform alone
 * does not perform clock-domain synchronization or make arbitrary sequences
 * lossless; successive source pointer values must differ by +/-1. */
uint32_t pc_cdc_gray_pointer_encode_u32(uint32_t binary_pointer);

#endif
