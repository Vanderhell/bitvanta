#include <stdint.h>

#include <bitvanta/bit_insert_u64.h>

int main(void)
{
    uint64_t result;
    if (!bitvanta_bit_insert_u64(UINT64_C(0xFFFF), 4u, 7u, 3u, &result)) {
        return 1;
    }
    return result == UINT64_C(0xFF3F) ? 0 : 2;
}
