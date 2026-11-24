#include <bitvanta/xorshift_star32.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
static uint32_t base(uint32_t x){x^=x<<13u;x^=x>>17u;x^=x<<5u;return x;}
int main(void)
{
    for(uint32_t s=0u;s<65536u;++s){const bitvanta_xorshift_star32_result r=bitvanta_xorshift_star32(s);const uint32_t x=base(s);CHECK(r.state==x&&r.output==x*UINT32_C(0x9E3779BB));}
    const bitvanta_xorshift_star32_result zero=bitvanta_xorshift_star32(0u);CHECK(zero.state==0u&&zero.output==0u);
    return 0;
}
