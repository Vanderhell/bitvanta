#ifndef RM_XORSHIFT64_H
#define RM_XORSHIFT64_H
#include <stdint.h>
/* One xorshift64 (13,7,17) transition; zero is a fixed point. */
uint64_t pc_xorshift64(uint64_t state);
#endif
