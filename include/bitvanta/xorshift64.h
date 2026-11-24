#ifndef BITVANTA_API_XORSHIFT64_H
#define BITVANTA_API_XORSHIFT64_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* One xorshift64 (13,7,17) transition; zero is a fixed point. */
uint64_t bitvanta_xorshift64(uint64_t state);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_XORSHIFT64_H */
