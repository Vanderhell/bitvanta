#include <bitvanta/mask_longest_run_u32.h>
#include <stddef.h>

bool bitvanta_mask_longest_run_u32(uint32_t mask, uint8_t *first_bit, uint8_t *width)
{
    uint8_t i = 0u, best_first = 0u, best_width = 0u;
    uint32_t bits = mask;
    if (mask == 0u || first_bit == NULL || width == NULL ||
        (void *)first_bit == (void *)width) return false;
    while (bits != 0u) {
        if ((bits & 1u) != 0u) {
            uint8_t start = i, run = 0u;
            while ((bits & 1u) != 0u) { ++run; ++i; bits >>= 1; }
            if (run > best_width) { best_first = start; best_width = run; }
        } else { ++i; bits >>= 1; }
    }
    *first_bit = best_first;
    *width = best_width;
    return true;
}
