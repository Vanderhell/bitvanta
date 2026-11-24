#include <stddef.h>
#include <bitvanta/bitstuff_count_u32.h>
#include <stdint.h>
#include <stdio.h>
#define CAP_BITS 512u
static uint32_t state=UINT32_C(0x2193B175);
static uint32_t next_u32(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static uint32_t reference_encoded_extra(const uint8_t *data,size_t bits){size_t i,out_bits=0u;unsigned ones=0u;uint8_t encoded[CAP_BITS+CAP_BITS/5u+2u];for(i=0u;i<bits;++i){unsigned bit=(unsigned)((data[i>>3]>>(i&7u))&1u);encoded[out_bits++]=(uint8_t)bit;if(bit){++ones;if(ones==5u){encoded[out_bits++]=0u;ones=0u;}}else ones=0u;}for(i=0u;i<out_bits;++i)if(encoded[i]>1u)return UINT32_MAX;return (uint32_t)(out_bits-bits);}
static int check(const uint8_t *data,size_t bits){uint32_t got=UINT32_C(0xDEADBEEF),ref=reference_encoded_extra(data,bits);return bitvanta_bitstuff_count_u32(data,bits,&got)&&got==ref;}
int main(void){uint8_t data[CAP_BITS/8u+1u];uint32_t n,v;uint64_t pattern;for(n=0u;n<=16u;++n){for(pattern=0u;pattern<(UINT64_C(1)<<n);++pattern){size_t j;for(j=0u;j<sizeof data;++j)data[j]=0u;for(j=0u;j<n;++j)if(((pattern>>j)&1u)!=0u)data[j>>3]|=(uint8_t)(1u<<(j&7u));if(!check(data,n))return 1;}}for(v=0u;v<UINT32_C(1000000);++v){size_t bits=(size_t)(next_u32()%(CAP_BITS+1u));size_t j;for(j=0u;j<sizeof data;++j)data[j]=(uint8_t)next_u32();if(!check(data,bits))return 2;} {uint32_t out=77u;if(bitvanta_bitstuff_count_u32(NULL,0u,&out)==0||out!=0u)return 3;out=77u;if(bitvanta_bitstuff_count_u32(NULL,1u,&out)||out!=77u)return 4;if(bitvanta_bitstuff_count_u32(data,1u,NULL))return 5;}puts("PASS 1,131,071 bitstuff oracle cases plus invalid-input checks");return 0;}
