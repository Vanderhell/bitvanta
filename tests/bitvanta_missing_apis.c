#include <stdint.h>
#include <stdio.h>

#include <bitvanta/bit_insert_u64.h>
#include <bitvanta/bit_transition.h>
#include <bitvanta/hamming_similarity.h>
#include <bitvanta/watchdog_task_missing_mask_u32.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        (void)fprintf(stderr, "check failed at %s:%d: %s\n", \
                      __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static uint32_t next_u32(uint32_t *state)
{
    *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);
    return *state;
}

static uint32_t reference_popcount(uint32_t value)
{
    uint32_t count = 0u;
    while (value != 0u) {
        count += value & 1u;
        value >>= 1u;
    }
    return count;
}

static uint32_t reference_similarity(uint32_t a, uint32_t b,
                                     unsigned bit_count)
{
    uint32_t mask = bit_count == 32u
        ? UINT32_MAX : ((UINT32_C(1) << bit_count) - 1u);
    uint32_t equal = bit_count - reference_popcount((a ^ b) & mask);
    uint64_t numerator = (uint64_t)equal * UINT64_C(65536);
    uint64_t quotient = numerator / bit_count;
    uint64_t remainder = numerator % bit_count;
    if (remainder > (uint64_t)bit_count - remainder ||
        (remainder == (uint64_t)bit_count - remainder &&
         (quotient & 1u) != 0u)) {
        ++quotient;
    }
    return (uint32_t)quotient;
}

static uint8_t reference_transitions(uint32_t pattern)
{
    uint8_t count = 0u;
    unsigned bit;
    for (bit = 0u; bit < 31u; ++bit) {
        count = (uint8_t)(count +
            (((pattern >> bit) ^ (pattern >> (bit + 1u))) & 1u));
    }
    return count;
}

static uint64_t reference_bit_insert(uint64_t value, uint8_t first,
                                     uint8_t last, uint64_t field)
{
    uint64_t result = value;
    unsigned bit;
    for (bit = first; bit <= last; ++bit) {
        uint64_t mask = UINT64_C(1) << bit;
        if (((field >> (bit - first)) & 1u) != 0u) {
            result |= mask;
        } else {
            result &= ~mask;
        }
    }
    return result;
}

int main(void)
{
    uint32_t seed = UINT32_C(0xB17A17A5);
    uint32_t i;
    uint64_t output64;
    uint32_t output32;

    CHECK(bitvanta_bit_insert_u64(UINT64_C(0xFFFFFFFFFFFFFFFF), 0u, 63u,
                            UINT64_C(0x0123456789ABCDEF), &output64));
    CHECK(output64 == UINT64_C(0x0123456789ABCDEF));
    output64 = UINT64_C(0xA5A5A5A5A5A5A5A5);
    CHECK(!bitvanta_bit_insert_u64(0u, 2u, 1u, 0u, &output64));
    CHECK(output64 == UINT64_C(0xA5A5A5A5A5A5A5A5));
    CHECK(!bitvanta_bit_insert_u64(0u, 0u, 63u, UINT64_MAX, NULL));

    CHECK(bitvanta_hamming_similarity_q_experiment(0u, 0u, 32u, &output32));
    CHECK(output32 == UINT32_C(65536));
    output32 = UINT32_C(0xA5A55A5A);
    CHECK(!bitvanta_hamming_similarity_q_experiment(0u, 0u, 0u, &output32));
    CHECK(output32 == UINT32_C(0xA5A55A5A));
    CHECK(!bitvanta_hamming_similarity_q_experiment(0u, 0u, 33u, &output32));
    CHECK(output32 == UINT32_C(0xA5A55A5A));
    CHECK(bitvanta_watchdog_task_missing_mask_u32(UINT32_MAX, 0u) == UINT32_MAX);
    CHECK(bitvanta_watchdog_task_missing_mask_u32(0u, UINT32_MAX) == 0u);

    for (i = 0u; i < UINT32_C(100000); ++i) {
        uint64_t value = ((uint64_t)next_u32(&seed) << 32u) |
                         next_u32(&seed);
        uint64_t field_source = ((uint64_t)next_u32(&seed) << 32u) |
                               next_u32(&seed);
        uint8_t first = (uint8_t)(next_u32(&seed) % 64u);
        uint8_t width = (uint8_t)(next_u32(&seed) % (64u - first) + 1u);
        uint8_t last = (uint8_t)(first + width - 1u);
        uint64_t field_mask = width == 64u ? UINT64_MAX :
            ((UINT64_C(1) << width) - 1u);
        uint64_t field = field_source & field_mask;
        uint32_t a = next_u32(&seed);
        uint32_t b = next_u32(&seed);
        unsigned bit_count = (unsigned)(next_u32(&seed) % 32u) + 1u;
        uint32_t expected = reference_similarity(a, b, bit_count);
        uint32_t required = next_u32(&seed);
        uint32_t alive = next_u32(&seed);

        CHECK(bitvanta_bit_insert_u64(value, first, last, field, &output64));
        CHECK(output64 == reference_bit_insert(value, first, last, field));
        CHECK(bitvanta_hamming_similarity_q_experiment(a, b, bit_count, &output32));
        CHECK(output32 == expected);
        CHECK(bitvanta_pattern_bit_transition_experiment(value >> 32u) ==
              reference_transitions((uint32_t)(value >> 32u)));
        CHECK(bitvanta_watchdog_task_missing_mask_u32(required, alive) ==
              (required & ~alive));
    }
    return 0;
}
