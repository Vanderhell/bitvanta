#include <stddef.h>
#include <bitvanta/bitstuff_needed_u32.h>
#include <stdint.h>
#include <stdio.h>
#define CAP_BITS 512u
static uint32_t state=UINT32_C(0x2206B175);
static uint32_t next_u32(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static uint32_t encoded_length(const uint8_t *data,size_t bits){size_t i,out=0u;unsigned ones=0u;uint8_t encoded[CAP_BITS+CAP_BITS/5u+2u];for(i=0u;i<bits;++i){unsigned bit=(unsigned)((data[i>>3]>>(i&7u))&1u);encoded[out++]=(uint8_t)bit;if(bit){++ones;if(ones==5u){encoded[out++]=0u;ones=0u;}}else ones=0u;}for(i=0u;i<out;++i)if(encoded[i]>1u)return UINT32_MAX;return (uint32_t)out;}
static int check(const uint8_t *data,size_t bits){uint32_t bound=UINT32_MAX;uint32_t actual=encoded_length(data,bits)-(uint32_t)bits;if(!bitvanta_bitstuff_needed_u32((uint32_t)bits,&bound))return 0;return actual<=bound;}
int main(void){uint8_t data[CAP_BITS/8u+1u];uint32_t n,i;uint64_t p;for(n=0u;n<=16u;++n)for(p=0u;p<(UINT64_C(1)<<n);++p){size_t j;for(j=0u;j<sizeof data;++j)data[j]=0u;for(j=0u;j<n;++j)if((p>>j)&1u)data[j>>3]|=(uint8_t)(1u<<(j&7u));if(!check(data,n))return 1;}for(i=0u;i<UINT32_C(1000000);++i){size_t bits=(size_t)(next_u32()%(CAP_BITS+1u)),j;for(j=0u;j<sizeof data;++j)data[j]=(uint8_t)next_u32();if(!check(data,bits))return 2;} {uint32_t out=99u;if(bitvanta_bitstuff_needed_u32(UINT32_MAX,&out)==0||out!=UINT32_MAX/5u)return 3;out=99u;if(bitvanta_bitstuff_needed_u32(1u,NULL)||out!=99u)return 4;}puts("PASS 1,065,536 stuffed-output-vs-worst-case cases");return 0;}
