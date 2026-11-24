#include <bitvanta/xorshift16.h>

uint16_t bitvanta_xorshift16(uint16_t state)
{
    state = (uint16_t)(state ^ ((uint32_t)state << 7u));
    state = (uint16_t)(state ^ ((uint32_t)state >> 9u));
    state = (uint16_t)(state ^ ((uint32_t)state << 8u));
    return state;
}
