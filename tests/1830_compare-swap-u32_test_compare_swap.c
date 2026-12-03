#include <bitvanta/compare_swap_u32.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(c) do { if (!(c)) { (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", __FILE__, __LINE__, #c); exit(EXIT_FAILURE); } } while (0)
#include <stdint.h>
#include <stddef.h>

static uint32_t state=UINT32_C(0x1830beef);
static uint32_t next_word(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
int main(void){uint32_t v[2],a,b,n;CHECK(!bitvanta_compare_swap_u32(NULL));
    v[0]=UINT32_MAX;v[1]=0;CHECK(bitvanta_compare_swap_u32(v)&&v[0]==0&&v[1]==UINT32_MAX);
    v[0]=9;v[1]=9;CHECK(bitvanta_compare_swap_u32(v)&&v[0]==9&&v[1]==9);
    for(a=0;a<256;++a)for(b=0;b<256;++b){v[0]=a;v[1]=b;CHECK(bitvanta_compare_swap_u32(v));CHECK(v[0]==(a<b?a:b)&&v[1]==(a<b?b:a));}
    for(n=0;n<200000;++n){a=next_word();b=next_word();v[0]=a;v[1]=b;CHECK(bitvanta_compare_swap_u32(v));CHECK(v[0]==(a<b?a:b)&&v[1]==(a<b?b:a));}
    return 0;}
