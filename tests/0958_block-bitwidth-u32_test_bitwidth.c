#include <bitvanta/block_bitwidth_u32.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)
static uint32_t state = UINT32_C(0x9586172b);
static uint32_t next_u32(void) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static uint8_t reference(uint32_t maximum)
{
    uint8_t width;
    if (maximum == 0u) return 0u;
    for (width = 1u; width <= 32u; ++width) {
        const uint64_t lower = UINT64_C(1) << (width - 1u);
        const uint64_t upper = UINT64_C(1) << width;
        if ((uint64_t)maximum >= lower && (uint64_t)maximum < upper) return width;
    }
    return 32u;
}
int main(void)
{
    uint32_t values[256]; uint8_t width = 99u; uint32_t iteration; size_t i;
    const uint32_t zero[] = { 0u, 0u, 0u };
    const uint32_t small[] = { 0u, 1u, 2u, 3u };
    const uint32_t full[] = { UINT32_MAX };
    CHECK(bitvanta_block_bitwidth_u32(zero, 3u, &width) && width == 0u);
    CHECK(bitvanta_block_bitwidth_u32(small, 4u, &width) && width == 2u);
    CHECK(bitvanta_block_bitwidth_u32(full, 1u, &width) && width == 32u);
    for (i = 0u; i < 32u; ++i) {
        const uint32_t bit = UINT32_C(1) << i;
        CHECK(bitvanta_block_bitwidth_u32(&bit, 1u, &width) && width == i + 1u);
    }
    CHECK(!bitvanta_block_bitwidth_u32(zero, 0u, &width) && width == 32u);
    CHECK(!bitvanta_block_bitwidth_u32(NULL, 1u, &width) && width == 32u);
    CHECK(!bitvanta_block_bitwidth_u32(zero, 3u, NULL));

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const size_t count = 1u + (size_t)(next_u32() & 255u);
        uint32_t maximum = 0u;
        for (i = 0u; i < count; ++i) {
            values[i] = next_u32();
            if (values[i] > maximum) maximum = values[i];
        }
        {
            const uint8_t expected = reference(maximum);
            CHECK(bitvanta_block_bitwidth_u32(values, count, &width));
            CHECK(width == expected);
        }
    }
    return 0;
}
