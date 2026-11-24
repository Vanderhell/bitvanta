#include <stddef.h>
#include <bitvanta/bitstuff_remove_count_u32.h>
#include <stdint.h>
#include <stdio.h>
#define CAP 512u
static uint32_t state=UINT32_C(0x2208B175);
static uint32_t next_u32(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static size_t stuff(const uint8_t *in,size_t n,uint8_t *out){size_t i,o=0u;unsigned ones=0u;for(i=0u;i<n;++i){unsigned bit=(unsigned)((in[i>>3]>>(i&7u))&1u);out[o++]=(uint8_t)bit;if(bit){++ones;if(ones==5u){out[o++]=0u;ones=0u;}}else ones=0u;}return o;}
static void pack(const uint8_t *bits,size_t n,uint8_t *bytes){size_t i;for(i=0u;i<(n+7u)/8u;++i)bytes[i]=0u;for(i=0u;i<n;++i)if(bits[i])bytes[i>>3]|=(uint8_t)(1u<<(i&7u));}
int main(void){uint8_t source[CAP],encoded[CAP+CAP/5u+2u],packed[(CAP+CAP/5u+9u)/8u];uint32_t n,k;uint64_t p;for(n=0u;n<=16u;++n)for(p=0u;p<(UINT64_C(1)<<n);++p){size_t i,len;uint32_t removed=99u;for(i=0u;i<(n+7u)/8u;++i)source[i]=0u;for(i=0u;i<n;++i)if((p>>i)&1u)source[i>>3]|=(uint8_t)(1u<<(i&7u));len=stuff(source,n,encoded);pack(encoded,len,packed);if(!bitvanta_bitstuff_remove_count_u32(packed,len,&removed)||removed!=len-n)return 1;}for(k=0u;k<UINT32_C(1000000);++k){size_t nbits=(size_t)(next_u32()%(CAP+1u)),i,len;uint32_t removed=0u;for(i=0u;i<(nbits+7u)/8u;++i)source[i]=(uint8_t)next_u32();len=stuff(source,nbits,encoded);pack(encoded,len,packed);if(!bitvanta_bitstuff_remove_count_u32(packed,len,&removed)||removed!=len-nbits)return 2;} {uint8_t bad[1]={0x3Fu};uint32_t out=77u;if(bitvanta_bitstuff_remove_count_u32(bad,6u,&out)||out!=77u)return 3;bad[0]=0x1Fu;if(bitvanta_bitstuff_remove_count_u32(bad,5u,&out)||out!=77u)return 4;if(!bitvanta_bitstuff_remove_count_u32(NULL,0u,&out)||out!=0u)return 5;}puts("PASS 1,131,074 encoder/destuffer count and malformed cases");return 0;}
