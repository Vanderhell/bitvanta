#include <bitvanta/mask_first_run_u32.h>
#include <stddef.h>

bool bitvanta_mask_first_run_u32(uint32_t mask, uint8_t *first_bit, uint8_t *width)
{
    uint8_t first = 0u, count = 0u;
    if (mask == 0u || first_bit == NULL || width == NULL ||
        (void *)first_bit == (void *)width) return false;
    while ((mask & 1u) == 0u) { ++first; mask >>= 1; }
    while ((mask & 1u) != 0u) { ++count; mask >>= 1; }
    *first_bit = first;
    *width = count;
    return true;
}
