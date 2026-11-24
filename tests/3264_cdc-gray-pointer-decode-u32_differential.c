#include <stdint.h>
#include <bitvanta/cdc_gray_pointer_decode_u32.h>

static uint32_t reference_decode(uint32_t gray)
{
    uint32_t result = 0u;
    uint32_t prefix = 0u;
    int bit;
    for (bit = 31; bit >= 0; --bit) {
        prefix ^= (gray >> (unsigned)bit) & 1u;
        result |= prefix << (unsigned)bit;
    }
    return result;
}

static uint32_t reference_encode(uint32_t binary)
{
    uint32_t result = 0u;
    int bit;
    for (bit = 0; bit < 32; ++bit) {
        uint32_t here = (binary >> (unsigned)bit) & 1u;
        uint32_t next = bit == 31 ? 0u : (binary >> ((unsigned)bit + 1u)) & 1u;
        result |= (here ^ next) << (unsigned)bit;
    }
    return result;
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
    uint32_t gray;
    uint32_t random_state = UINT32_C(0x3264a55a);
    uint32_t checks = 0u;

    for (gray = 0u; gray < UINT32_C(65536); ++gray) {
        uint32_t binary = bitvanta_cdc_gray_pointer_decode_u32(gray);
        if (binary != reference_decode(gray)) return 1;
        if (reference_encode(binary) != gray) return 2;
        ++checks;
    }
    for (gray = 0u; gray < UINT32_C(1000000); ++gray) {
        uint32_t value = next_random(&random_state);
        uint32_t binary = bitvanta_cdc_gray_pointer_decode_u32(value);
        if (binary != reference_decode(value)) return 3;
        if (reference_encode(binary) != value) return 4;
        ++checks;
    }
    return checks == UINT32_C(1065536) ? 0 : 5;
}
