#include <bitvanta/bit_transition.h>
#include <stdint.h>
uint8_t bitvanta_pattern_bit_transition_experiment(uint32_t pattern)
{
    uint32_t x=(pattern^(pattern>>1u))&UINT32_C(0x7fffffff);
    x-= (x>>1u)&UINT32_C(0x55555555);
    x=(x&UINT32_C(0x33333333))+((x>>2u)&UINT32_C(0x33333333));
    x=(x+(x>>4u))&UINT32_C(0x0f0f0f0f);x+=x>>8u;x+=x>>16u;
    return (uint8_t)(x&UINT32_C(0x3f));
}
