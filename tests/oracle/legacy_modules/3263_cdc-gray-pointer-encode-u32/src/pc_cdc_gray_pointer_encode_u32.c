#include "pc_cdc_gray_pointer_encode_u32.h"

uint32_t pc_cdc_gray_pointer_encode_u32(uint32_t binary_pointer)
{
    return binary_pointer ^ (binary_pointer >> 1u);
}
