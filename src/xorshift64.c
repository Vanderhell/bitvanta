#include <bitvanta/xorshift64.h>

uint64_t bitvanta_xorshift64(uint64_t state)
{
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}
