#include <bitvanta/bitplane_extract_u32.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)
static uint32_t state = UINT32_C(0x9538421b);
static uint32_t next_u32(void) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static uint32_t reference(const uint32_t words[32], uint8_t plane)
{
    uint32_t result = 0u; unsigned i;
    for (i = 0u; i < 32u; ++i) if (((words[i] >> plane) & 1u) != 0u) result |= UINT32_C(1) << i;
    return result;
}
int main(void)
{
    uint32_t words[32], out = 123u, expected;
    uint32_t iteration; unsigned i, plane;
    for (plane = 0u; plane < 32u; ++plane) for (i = 0u; i < 32u; ++i) {
        unsigned j; for (j = 0u; j < 32u; ++j) words[j] = j == i ? (UINT32_C(1) << plane) : 0u;
        CHECK(bitvanta_bitplane_extract_u32(words, (uint8_t)plane, &out));
        CHECK(out == (UINT32_C(1) << i));
    }
    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint8_t p = (uint8_t)(next_u32() & 31u);
        for (i = 0u; i < 32u; ++i) words[i] = next_u32();
        expected = reference(words, p);
        CHECK(bitvanta_bitplane_extract_u32(words, p, &out));
        CHECK(out == expected);
    }
    for (i = 0u; i < 32u; ++i) words[i] = UINT32_MAX;
    CHECK(bitvanta_bitplane_extract_u32(words, 31u, &out) && out == UINT32_MAX);
    CHECK(bitvanta_bitplane_extract_u32(words, 0u, &out) && out == UINT32_MAX);
    out = 123u;
    CHECK(!bitvanta_bitplane_extract_u32(words, 32u, &out) && out == 123u);
    CHECK(!bitvanta_bitplane_extract_u32(NULL, 0u, &out) && out == 123u);
    CHECK(!bitvanta_bitplane_extract_u32(words, 0u, NULL));
    return 0;
}
