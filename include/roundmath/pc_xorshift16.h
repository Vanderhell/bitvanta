#ifndef RM_XORSHIFT16_H
#define RM_XORSHIFT16_H
#include <stdint.h>
/* One 16-bit xorshift-798 state transition; zero remains zero. */
uint16_t pc_xorshift16(uint16_t state);
#endif
