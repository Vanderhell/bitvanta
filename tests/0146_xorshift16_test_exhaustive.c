#include <bitvanta/xorshift16.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
static uint16_t oracle(uint16_t s){s=(uint16_t)(s^((uint32_t)s<<7u));s=(uint16_t)(s^((uint32_t)s>>9u));s=(uint16_t)(s^((uint32_t)s<<8u));return s;}
int main(void)
{
    static bool seen[65536]={false};
    for(uint32_t value=0u;value<65536u;++value)CHECK(bitvanta_xorshift16((uint16_t)value)==oracle((uint16_t)value));
    uint16_t state=1u;
    for(unsigned i=0u;i<65535u;++i){CHECK(state!=0u&&!seen[state]);seen[state]=true;state=bitvanta_xorshift16(state);}
    CHECK(state==1u);
    for(unsigned value=1u;value<65536u;++value)CHECK(seen[value]);
    CHECK(bitvanta_xorshift16(0u)==0u);
    return 0;
}
