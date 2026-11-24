#ifndef BITVANTA_API_NIBBLE_SUM_U32_H
#define BITVANTA_API_NIBBLE_SUM_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Sum the eight base-16 digits of value; result range is 0..120. */
uint8_t bitvanta_nibble_sum_u32(uint32_t value);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_NIBBLE_SUM_U32_H */
