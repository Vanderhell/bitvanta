#include <bitvanta/permute_xor_rotate_u32.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
    for(unsigned a=0u;a<32u;++a)for(unsigned b=0u;b<32u;++b){uint32_t basis[32];for(unsigned bit=0u;bit<32u;++bit)basis[bit]=bitvanta_permute_xor_rotate_u32(UINT32_C(1)<<bit,(uint8_t)a,(uint8_t)b);uint32_t pivots[32]={0};for(unsigned bit=0u;bit<32u;++bit){uint32_t row=basis[bit];for(unsigned k=0u;k<32u&&row!=0u;++k){const uint32_t flag=UINT32_C(1)<<k;if((row&flag)!=0u){if(pivots[k]!=0u)row^=pivots[k];else{pivots[k]=row;break;}}}CHECK(row!=0u);}}
    CHECK(bitvanta_permute_xor_rotate_u32(UINT32_C(0x12345678),0u,0u)==UINT32_C(0x12345678));
    CHECK(bitvanta_permute_xor_rotate_u32(UINT32_MAX,32u,64u)==UINT32_MAX);
    return 0;
}
