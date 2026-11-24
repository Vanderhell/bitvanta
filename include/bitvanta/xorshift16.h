#ifndef BITVANTA_API_XORSHIFT16_H
#define BITVANTA_API_XORSHIFT16_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* One 16-bit xorshift-798 state transition; zero remains zero. */
uint16_t bitvanta_xorshift16(uint16_t state);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_XORSHIFT16_H */
