#include <bitvanta/xorshift64.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
static uint64_t reference(uint64_t x){x^=x<<13u;x^=x>>7u;x^=x<<17u;return x;}
int main(void)
{
    CHECK(bitvanta_xorshift64(0u)==0u);
    CHECK(bitvanta_xorshift64(1u)==UINT64_C(0x0000000040822041));
    CHECK(bitvanta_xorshift64(UINT64_C(0x0123456789ABCDEF))==reference(UINT64_C(0x0123456789ABCDEF)));
    CHECK(bitvanta_xorshift64(UINT64_MAX)==reference(UINT64_MAX));
    return 0;
}
