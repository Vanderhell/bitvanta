#include <bitvanta/bitstuff_needed_u32.h>
#include <stddef.h>

bool bitvanta_bitstuff_needed_u32(uint32_t input_bits, uint32_t *max_inserted_bits)
{
    if (max_inserted_bits == NULL) return false;
    *max_inserted_bits = input_bits / UINT32_C(5);
    return true;
}
