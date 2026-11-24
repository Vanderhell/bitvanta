#include <bitvanta/distance_hamming_bytes_u32.h>

bool bitvanta_distance_hamming_bytes_u32(const uint8_t *a, const uint8_t *b,
                                   uint32_t length, uint32_t *out)
{
    uint32_t i;
    uint32_t count = 0u;
    if (out == 0 || (length != 0u && (a == 0 || b == 0))) return false;
    for (i = 0u; i < length; ++i) {
        if (a[i] != b[i]) ++count;
    }
    *out = count;
    return true;
}
