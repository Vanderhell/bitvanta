#ifndef RM_BYTE_SUM_U32_H
#define RM_BYTE_SUM_U32_H
#include <stdint.h>
/* Sum the four octets of one uint32 value; result range is 0..1020. */
uint16_t pc_byte_sum_u32(uint32_t value);
#endif
