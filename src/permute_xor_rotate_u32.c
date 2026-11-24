#include <bitvanta/permute_xor_rotate_u32.h>

static uint32_t rotate_left(uint32_t value, unsigned amount)
{
    amount &= 31u;
    const unsigned reverse = (32u - amount) & 31u;
    return (value << amount) | (value >> reverse);
}

uint32_t bitvanta_permute_xor_rotate_u32(uint32_t value, uint8_t rotation_a, uint8_t rotation_b)
{
    return value ^ rotate_left(value, rotation_a) ^ rotate_left(value, rotation_b);
}
