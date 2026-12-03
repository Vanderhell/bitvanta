#include <bitvanta/bitplane_insert_u32.h>
#include <bitvanta/bitplane_extract_u32.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)
static uint32_t state = UINT32_C(0x9543281d);
static uint32_t next_u32(void) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static uint32_t reference_word(uint32_t old_word, unsigned plane, uint32_t bits, unsigned index)
{
    const uint32_t mask = UINT32_C(1) << plane;
    return (old_word & ~mask) | (((bits >> index) & 1u) != 0u ? mask : 0u);
}
int main(void)
{
    uint32_t words[32], before[32], extracted = 0u;
    uint32_t iteration; unsigned i;
    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint8_t plane = (uint8_t)(next_u32() & 31u);
        const uint32_t bits = next_u32();
        for (i = 0u; i < 32u; ++i) words[i] = before[i] = next_u32();
        CHECK(bitvanta_bitplane_insert_u32(words, plane, bits));
        for (i = 0u; i < 32u; ++i) CHECK(words[i] == reference_word(before[i], plane, bits, i));
        CHECK(bitvanta_bitplane_extract_u32(words, plane, &extracted) && extracted == bits);
    }
    for (i = 0u; i < 32u; ++i) words[i] = before[i] = i;
    CHECK(!bitvanta_bitplane_insert_u32(words, 32u, UINT32_MAX));
    for (i = 0u; i < 32u; ++i) CHECK(words[i] == before[i]);
    CHECK(!bitvanta_bitplane_insert_u32(NULL, 0u, 0u));
    return 0;
}
