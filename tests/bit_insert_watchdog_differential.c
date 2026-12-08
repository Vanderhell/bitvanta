#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#include <bitvanta/bit_insert_u64.h>
#include <bitvanta/watchdog_task_missing_mask_u32.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);
    return *state;
}

static uint64_t next_u64(uint32_t *state)
{
    return ((uint64_t)next_u32(state) << 32u) | next_u32(state);
}

static int field_fits(uint64_t field, unsigned width)
{
    unsigned bit;
    for (bit = width; bit < 64u; ++bit) {
        if ((field & (UINT64_C(1) << bit)) != 0u) return 0;
    }
    return 1;
}

static uint64_t insert_reference(uint64_t value, unsigned first,
                                 unsigned last, uint64_t field)
{
    unsigned position;
    for (position = first; position <= last; ++position) {
        const unsigned field_bit = position - first;
        const uint64_t position_mask = UINT64_C(1) << position;
        if ((field & (UINT64_C(1) << field_bit)) != 0u)
            value |= position_mask;
        else
            value &= ~position_mask;
    }
    return value;
}

static uint32_t missing_reference(uint32_t required, uint32_t alive)
{
    uint32_t result = 0u;
    unsigned bit;
    for (bit = 0u; bit < 32u; ++bit) {
        const uint32_t mask = UINT32_C(1) << bit;
        if ((required & mask) != 0u && (alive & mask) == 0u) result |= mask;
    }
    return result;
}

static int test_bit_insert(void)
{
    uint32_t state = UINT32_C(0x61b17a2d);
    unsigned first, last;
    uint32_t iteration;

    for (first = 0u; first < 64u; ++first) {
        for (last = first; last < 64u; ++last) {
            const unsigned width = last - first + 1u;
            uint64_t value = UINT64_C(0xa59c3e71d042b68f);
            uint64_t field = width == 64u ? UINT64_MAX
                : ((UINT64_C(1) << width) - UINT64_C(1));
            uint64_t actual = 0u;
            const uint64_t expected = insert_reference(value, first, last, field);
            CHECK(bitvanta_bit_insert_u64(value, (uint8_t)first, (uint8_t)last,
                                          field, &actual));
            CHECK(actual == expected);
            if (width < 64u) {
                actual = UINT64_C(0xfeedfacecafebeef);
                CHECK(!bitvanta_bit_insert_u64(value, (uint8_t)first,
                                                (uint8_t)last,
                                                UINT64_C(1) << width, &actual));
                CHECK(actual == UINT64_C(0xfeedfacecafebeef));
            }
        }
    }

    for (iteration = 0u; iteration < UINT32_C(100000); ++iteration) {
        const uint64_t value = next_u64(&state);
        const unsigned start = next_u32(&state) & 63u;
        const unsigned end = start + (next_u32(&state) % (64u - start));
        const unsigned width = end - start + 1u;
        const uint64_t raw_field = next_u64(&state);
        const uint64_t field = width == 64u ? raw_field
            : raw_field & ((UINT64_C(1) << width) - UINT64_C(1));
        uint64_t actual = UINT64_C(0x123456789abcdef0);
        const uint64_t expected = insert_reference(value, start, end, field);
        CHECK(field_fits(field, width));
        CHECK(bitvanta_bit_insert_u64(value, (uint8_t)start, (uint8_t)end,
                                      field, &actual));
        CHECK(actual == expected);

        if (width < 64u) {
            const uint64_t sentinel = UINT64_C(0x0fedcba987654321);
            actual = sentinel;
            CHECK(!bitvanta_bit_insert_u64(value, (uint8_t)start, (uint8_t)end,
                                           field | (UINT64_C(1) << width), &actual));
            CHECK(actual == sentinel);
        }
    }

    {
        uint64_t output = UINT64_C(0x0123456789abcdef);
        const uint64_t sentinel = output;
        CHECK(!bitvanta_bit_insert_u64(0u, 5u, 4u, 0u, &output));
        CHECK(output == sentinel);
        CHECK(!bitvanta_bit_insert_u64(0u, 0u, 64u, 0u, &output));
        CHECK(output == sentinel);
        CHECK(!bitvanta_bit_insert_u64(0u, 0u, 0u, 0u, NULL));
        CHECK(bitvanta_bit_insert_u64(UINT64_C(0x1234), 0u, 63u,
                                      UINT64_C(0xfedcba9876543210), &output));
        CHECK(output == UINT64_C(0xfedcba9876543210));
    }
    return 0;
}

static int test_watchdog_mask(void)
{
    uint32_t state = UINT32_C(0x90d3a571);
    uint32_t iteration;
    static const uint32_t edges[] = {
        0u, 1u, UINT32_C(0x80000000), UINT32_MAX,
        UINT32_C(0x55555555), UINT32_C(0xaaaaaaaa)
    };
    size_t i, j;
    for (i = 0u; i < sizeof(edges) / sizeof(edges[0]); ++i) {
        for (j = 0u; j < sizeof(edges) / sizeof(edges[0]); ++j) {
            CHECK(bitvanta_watchdog_task_missing_mask_u32(edges[i], edges[j]) ==
                  missing_reference(edges[i], edges[j]));
        }
    }
    for (iteration = 0u; iteration < UINT32_C(100000); ++iteration) {
        const uint32_t required = next_u32(&state);
        const uint32_t alive = next_u32(&state);
        CHECK(bitvanta_watchdog_task_missing_mask_u32(required, alive) ==
              missing_reference(required, alive));
    }
    return 0;
}

int main(void)
{
    const int insert_status = test_bit_insert();
    const int watchdog_status = test_watchdog_mask();
    return insert_status != 0 ? insert_status : watchdog_status;
}
