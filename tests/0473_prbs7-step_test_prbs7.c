#include <bitvanta/prbs7_step.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(c) do { if (!(c)) { (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", __FILE__, __LINE__, #c); exit(EXIT_FAILURE); } } while (0)
#include <stdint.h>
int main(void)
{
    uint8_t state=1u,bit,reference=1u;
    for(uint32_t n=0;n<1000000u;++n) {
        uint8_t expected=(uint8_t)((reference>>6u)&1u);
        reference=(uint8_t)(((reference<<1u)&0x7fu)|
                    (((reference>>6u)^(reference>>5u))&1u));
        CHECK(bitvanta_prbs7_step(&state,&bit));
        CHECK(bit==expected && state==reference);
    }
    for(uint32_t n=0;n<(127u-(1000000u%127u))%127u;++n)
        CHECK(bitvanta_prbs7_step(&state,&bit));
    CHECK(state==1u);
    state=0u; bit=1u;
    CHECK(!bitvanta_prbs7_step(&state,&bit) && state==0u && bit==1u);
    CHECK(!bitvanta_prbs7_step(NULL,&bit));
    CHECK(!bitvanta_prbs7_step(&state,NULL));
    return 0;
}
