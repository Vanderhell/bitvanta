#ifndef RM_NIBBLE_SUM_U32_H
#define RM_NIBBLE_SUM_U32_H
#include <stdint.h>
/* Sum the eight base-16 digits of value; result range is 0..120. */
uint8_t pc_nibble_sum_u32(uint32_t value);
#endif
