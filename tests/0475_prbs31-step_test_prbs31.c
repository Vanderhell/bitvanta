#include <bitvanta/prbs31_step.h>
#include <assert.h>
#include <stdint.h>
int main(void)
{
    uint32_t state=1u;uint8_t bit;
    for(uint32_t n=0;n<1000000u;++n)assert(bitvanta_experiment_prbs31_step(&state,&bit));
    assert(state==UINT32_C(0x3f45f8c7));
    state=0u;bit=1u;
    assert(!bitvanta_experiment_prbs31_step(&state,&bit)&&state==0u&&bit==1u);
    return 0;
}
