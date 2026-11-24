#ifndef BITVANTA_API_XORSHIFT_STAR32_H
#define BITVANTA_API_XORSHIFT_STAR32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t state;
    uint32_t output;
} bitvanta_xorshift_star32_result;
/* Advance xorshift32 (13,17,5), then multiply the output by odd constant
 * 0x9E3779BB. Result state remains caller-owned. */
bitvanta_xorshift_star32_result bitvanta_xorshift_star32(uint32_t state);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_XORSHIFT_STAR32_H */
