#include <bitvanta/cdc_gray_pointer_decode_u32.h>

uint32_t bitvanta_cdc_gray_pointer_decode_u32(uint32_t gray_pointer)
{
    uint32_t binary_pointer = gray_pointer;
    binary_pointer ^= binary_pointer >> 1u;
    binary_pointer ^= binary_pointer >> 2u;
    binary_pointer ^= binary_pointer >> 4u;
    binary_pointer ^= binary_pointer >> 8u;
    binary_pointer ^= binary_pointer >> 16u;
    return binary_pointer;
}
