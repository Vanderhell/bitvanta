#ifndef BITVANTA_API_BYTE_SUM_U32_H
#define BITVANTA_API_BYTE_SUM_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Sum the four octets of one uint32 value; result range is 0..1020. */
uint16_t bitvanta_byte_sum_u32(uint32_t value);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_BYTE_SUM_U32_H */
