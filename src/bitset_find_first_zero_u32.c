#include <bitvanta/bitset_find_first_zero_u32.h>

bool bitvanta_bitset_find_first_zero_u32(uint32_t word, uint32_t *index)
{
    if (index == 0 || word == UINT32_MAX) {
        return false;
    }
    uint32_t i = 0u;
    while (((word >> i) & UINT32_C(1)) != 0u) {
        ++i;
    }
    *index = i;
    return true;
}
