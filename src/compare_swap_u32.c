#include <bitvanta/compare_swap_u32.h>
#include <stddef.h>

bool bitvanta_compare_swap_u32(uint32_t values[2])
{
    uint32_t tmp;
    if (values == NULL) return false;
    if (values[0] > values[1]) {
        tmp = values[0];
        values[0] = values[1];
        values[1] = tmp;
    }
    return true;
}
