#include <bitvanta/permutation_parity_u32.h>
#include <stddef.h>

bool bitvanta_permutation_parity_u32(const uint32_t *permutation, size_t length, uint8_t *parity)
{
    if (permutation == NULL || parity == NULL || length == 0u || length > 32u) return false;
    uint32_t seen = 0u;
    uint8_t result = 0u;
    for (size_t i = 0u; i < length; ++i) {
        uint32_t value = permutation[i];
        if (value >= length) return false;
        uint32_t bit = UINT32_C(1) << value;
        if ((seen & bit) != 0u) return false;
        seen |= bit;
        for (size_t j = 0u; j < i; ++j) result ^= (uint8_t)(permutation[j] > value);
    }
    *parity = result;
    return true;
}
