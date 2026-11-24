#include <bitvanta/bitreversal_index_u32.h>

bool bitvanta_bitreversal_index_u32(uint32_t index, uint8_t width, uint32_t *reversed)
{
    uint32_t result = 0u;
    uint8_t bit;
    if (reversed == 0 || width > 32u) return false;
    if (width < 32u && (index >> width) != 0u) return false;
    for (bit = 0u; bit < width; ++bit) {
        result = (result << 1) | ((index >> bit) & 1u);
    }
    *reversed = result;
    return true;
}
