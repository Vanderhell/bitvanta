#include <bitvanta/byte_xor_u32.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(c) do { if (!(c)) { (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", __FILE__, __LINE__, #c); exit(EXIT_FAILURE); } } while (0)
static uint32_t st=1985u;static uint32_t rng(void){st^=st<<13;st^=st>>17;st^=st<<5;return st;}
static uint8_t oracle(uint32_t x){return (uint8_t)((x&255u)^((x>>8)&255u)^((x>>16)&255u)^((x>>24)&255u));}
int main(void){unsigned p,b,t;for(p=0;p<4;p++)for(b=0;b<256;b++){uint32_t x=(uint32_t)b<<(8*p);CHECK(bitvanta_byte_xor_u32(x)==b);}CHECK(bitvanta_byte_xor_u32(UINT32_MAX)==0);for(t=0;t<100000;t++){uint32_t x=rng();CHECK(bitvanta_byte_xor_u32(x)==oracle(x));}puts("PASS: 1024 byte-position cases + 100000 seeded words");return 0;}
