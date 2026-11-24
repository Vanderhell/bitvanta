#include <bitvanta/bitstuff_count_u32.h>
#include <stddef.h>

bool bitvanta_bitstuff_count_u32(const uint8_t *data, size_t bit_length,
                           uint32_t *inserted_count)
{
    size_t i;
    unsigned ones = 0u;
    uint32_t count = 0u;
    if (inserted_count == NULL || (bit_length != 0u && data == NULL)) {
        return false;
    }
    for (i = 0u; i < bit_length; ++i) {
        unsigned bit = (unsigned)((data[i >> 3] >> (i & 7u)) & UINT8_C(1));
        if (bit != 0u) {
            ++ones;
            if (ones == 5u) {
                if (count == UINT32_MAX) return false;
                ++count;
                ones = 0u;
            }
        } else {
            ones = 0u;
        }
    }
    *inserted_count = count;
    return true;
}
