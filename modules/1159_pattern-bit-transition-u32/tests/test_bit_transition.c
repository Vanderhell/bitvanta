#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "../include/bit_transition.h"
#include "../../../../include/roundmath/pattern_bit_transition_u32.h"
#include "../../../../include/roundmath/mask_count_runs_u32.h"

static uint8_t reference(uint32_t x)
{
    unsigned n=0u;
    for(unsigned i=0u;i<31u;++i) n+=(unsigned)(((x>>i)^(x>>(i+1u)))&1u);
    return (uint8_t)n;
}
static void check(uint32_t x)
{
    uint8_t r=reference(x);
    assert(pc_pattern_bit_transition_experiment(x)==r);
    assert(pc_pattern_bit_transition_u32(x)==r);
    assert(pc_mask_count_runs_u32(x)+pc_mask_count_runs_u32(~x)-1u==r);
    uint32_t rev=0u;for(unsigned i=0u;i<32u;++i)rev|=((x>>i)&1u)<<(31u-i);
    assert(pc_pattern_bit_transition_u32(rev)==r);
    assert(pc_pattern_bit_transition_u32(~x)==r);
}
int main(void)
{
    uint32_t state=UINT32_C(0x1159cafe);
    assert(pc_pattern_bit_transition_u32(0u)==0u);
    assert(pc_pattern_bit_transition_u32(UINT32_MAX)==0u);
    assert(pc_pattern_bit_transition_u32(UINT32_C(0xaaaaaaaa))==31u);
    assert(pc_pattern_bit_transition_u32(1u)==1u);
    assert(pc_pattern_bit_transition_u32(UINT32_C(0x80000000))==1u);
    for(uint32_t x=0u;x<65536u;++x)check(x);
    for(unsigned i=0u;i<1000000u;++i){state=state*UINT32_C(1664525)+UINT32_C(1013904223);check(state);}
    puts("Transition count exhaustive 16-bit domain + 1M seeded + properties: PASS");
    return 0;
}
