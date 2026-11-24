#include <bitvanta/xorshift_star32.h>

bitvanta_xorshift_star32_result bitvanta_xorshift_star32(uint32_t state)
{
    state ^= state << 13u;
    state ^= state >> 17u;
    state ^= state << 5u;
    const bitvanta_xorshift_star32_result result = {
        state,
        state * UINT32_C(0x9E3779BB)
    };
    return result;
}
