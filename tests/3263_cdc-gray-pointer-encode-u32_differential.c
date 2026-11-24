#include <stdint.h>
#include <bitvanta/cdc_gray_pointer_encode_u32.h>

static uint32_t reference_gray(uint32_t value)
{
    uint32_t result = 0u;
    int bit;
    for (bit = 0; bit < 32; ++bit) {
        uint32_t current = (value >> (unsigned)bit) & 1u;
        uint32_t next = bit == 31 ? 0u : (value >> ((unsigned)bit + 1u)) & 1u;
        result |= (current ^ next) << (unsigned)bit;
    }
    return result;
}

static uint32_t popcount(uint32_t value)
{
    uint32_t folded = value;
    folded -= (folded >> 1u) & UINT32_C(0x55555555);
    folded = (folded & UINT32_C(0x33333333)) +
             ((folded >> 2u) & UINT32_C(0x33333333));
    folded = (folded + (folded >> 4u)) & UINT32_C(0x0f0f0f0f);
    folded += folded >> 8u;
    folded += folded >> 16u;
    return folded & UINT32_C(0x3f);
}

static uint32_t next_random(uint32_t *state)
{
    uint32_t value = *state;
    value ^= value << 13u;
    value ^= value >> 17u;
    value ^= value << 5u;
    *state = value;
    return value;
}

int main(void)
{
    uint32_t i;
    uint32_t random_state = UINT32_C(0x3263a55a);
    uint32_t checks = 0u;

    for (i = 0u; i < UINT32_C(65536); ++i) {
        uint32_t encoded = bitvanta_cdc_gray_pointer_encode_u32(i);
        uint32_t next = (i + 1u) & UINT32_C(0xffff);
        if (encoded != reference_gray(i)) return 1;
        if (popcount(encoded ^ bitvanta_cdc_gray_pointer_encode_u32(next)) != 1u) return 2;
        ++checks;
    }
    if (bitvanta_cdc_gray_pointer_encode_u32(UINT32_MAX) != reference_gray(UINT32_MAX)) return 3;
    if (popcount(bitvanta_cdc_gray_pointer_encode_u32(UINT32_MAX) ^
                 bitvanta_cdc_gray_pointer_encode_u32(0u)) != 1u) return 4;

    for (i = 0u; i < UINT32_C(1000000); ++i) {
        uint32_t value = next_random(&random_state);
        if (bitvanta_cdc_gray_pointer_encode_u32(value) != reference_gray(value)) return 5;
        ++checks;
    }
    return checks == UINT32_C(1065536) ? 0 : 6;
}
