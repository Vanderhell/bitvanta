#include <bitvanta/prbs7_step.h>
#include <assert.h>
#include <stdint.h>
int main(void)
{
    uint8_t state=1u,bit;
    for(uint32_t n=0;n<1000000u;++n)assert(bitvanta_experiment_prbs7_step(&state,&bit));
    for(uint32_t n=0;n<(127u-(1000000u%127u))%127u;++n)
        assert(bitvanta_experiment_prbs7_step(&state,&bit));
    assert(state==1u);
    return 0;
}
