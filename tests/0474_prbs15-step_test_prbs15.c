#include <bitvanta/prbs15_step.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(c) do { if (!(c)) { (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", __FILE__, __LINE__, #c); exit(EXIT_FAILURE); } } while (0)
#include <stdint.h>
int main(void)
{
    uint16_t state=1u,reference=1u;uint8_t bit;
    for(uint32_t n=0;n<1000000u;++n) {
        uint8_t expected=(uint8_t)((reference>>14u)&1u);
        reference=(uint16_t)(((reference<<1u)&0x7fffu)|
                    (((reference>>14u)^(reference>>13u))&1u));
        CHECK(bitvanta_prbs15_step(&state,&bit));
        CHECK(bit==expected && state==reference);
    }
    for(uint32_t n=0;n<(32767u-(1000000u%32767u))%32767u;++n)
        CHECK(bitvanta_prbs15_step(&state,&bit));
    CHECK(state==1u);
    state=0u; bit=1u;
    CHECK(!bitvanta_prbs15_step(&state,&bit) && state==0u && bit==1u);
    CHECK(!bitvanta_prbs15_step(NULL,&bit));
    CHECK(!bitvanta_prbs15_step(&state,NULL));
    return 0;
}
