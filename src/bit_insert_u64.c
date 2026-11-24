#include <bitvanta/bit_insert_u64.h>
#include <stddef.h>
bool bitvanta_bit_insert_u64(uint64_t value, uint8_t first_bit, uint8_t last_bit,
                       uint64_t field, uint64_t *result)
{
    uint32_t width;
    uint64_t low_mask, field_mask, inserted;
    if (result == NULL || first_bit > last_bit || last_bit > 63u) return false;
    width = (uint32_t)last_bit - (uint32_t)first_bit + 1u;
    low_mask = width == 64u ? UINT64_MAX : ((UINT64_C(1) << width) - 1u);
    if ((field & ~low_mask) != 0u) return false;
    field_mask = low_mask << first_bit;
    inserted = (value & ~field_mask) | (field << first_bit);
    *result = inserted;
    return true;
}
