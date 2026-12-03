#include <bitvanta/prbs31_step.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(c) do { if (!(c)) { (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", __FILE__, __LINE__, #c); exit(EXIT_FAILURE); } } while (0)
#include <stdint.h>
int main(void)
{
    uint32_t state=1u,reference=1u;uint8_t bit;
    for(uint32_t n=0;n<1000000u;++n) {
        uint8_t expected=(uint8_t)((reference>>30u)&1u);
        reference=((reference<<1u)&UINT32_C(0x7fffffff))|
                  (((reference>>30u)^(reference>>27u))&1u);
        CHECK(bitvanta_prbs31_step(&state,&bit));
        CHECK(bit==expected && state==reference);
    }
    CHECK(state==UINT32_C(0x3f45f8c7));
    state=0u;bit=1u;
    CHECK(!bitvanta_prbs31_step(&state,&bit)&&state==0u&&bit==1u);
    CHECK(!bitvanta_prbs31_step(NULL,&bit));
    CHECK(!bitvanta_prbs31_step(&state,NULL));
    state=UINT32_C(0x80000000); bit=1u;
    CHECK(!bitvanta_prbs31_step(&state,&bit) && state==UINT32_C(0x80000000) && bit==1u);
    return 0;
}
