#ifndef RM_XORSHIFT_STAR32_H
#define RM_XORSHIFT_STAR32_H
#include <stdint.h>
typedef struct {
    uint32_t state;
    uint32_t output;
} pc_xorshift_star32_result;
/* Advance xorshift32 (13,17,5), then multiply the output by odd constant
 * 0x9E3779BB. Result state remains caller-owned. */
pc_xorshift_star32_result pc_xorshift_star32(uint32_t state);
#endif
