#include <bitvanta/bitset_find_first_one_u32.h>

bool bitvanta_bitset_find_first_one_u32(uint32_t word, uint32_t *index)
{
    if (index == 0 || word == 0u) {
        return false;
    }
    uint32_t i = 0u;
    while (((word >> i) & UINT32_C(1)) == 0u) {
        ++i;
    }
    *index = i;
    return true;
}
