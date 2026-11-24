#include <bitvanta/prbs15_step.h>
#include <assert.h>
#include <stdint.h>
int main(void)
{
    uint16_t state=1u;uint8_t bit;
    for(uint32_t n=0;n<1000000u;++n)assert(bitvanta_experiment_prbs15_step(&state,&bit));
    for(uint32_t n=0;n<(32767u-(1000000u%32767u))%32767u;++n)
        assert(bitvanta_experiment_prbs15_step(&state,&bit));
    assert(state==1u);
    return 0;
}
