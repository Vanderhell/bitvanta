#include <bitvanta/nibble_sum_u32.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t st=1983u;static uint32_t rng(void){st^=st<<13;st^=st>>17;st^=st<<5;return st;}
static uint8_t oracle(uint32_t x){uint8_t s=0;for(unsigned i=0;i<8;i++){s=(uint8_t)(s+(x&15u));x>>=4;}return s;}
int main(void){unsigned p,d,t;for(p=0;p<8;p++)for(d=0;d<16;d++){uint32_t x=(uint32_t)d<<(4*p);assert(bitvanta_nibble_sum_u32(x)==d);}assert(bitvanta_nibble_sum_u32(UINT32_MAX)==120);for(t=0;t<100000;t++){uint32_t x=rng();assert(bitvanta_nibble_sum_u32(x)==oracle(x));}puts("PASS: 128 digit-position cases + 100000 seeded uint32 values");return 0;}
