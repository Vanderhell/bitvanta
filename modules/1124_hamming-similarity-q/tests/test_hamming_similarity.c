#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "../include/hamming_similarity.h"
#include "../../../../include/roundmath/pc_hamming_similarity_q.h"

static uint32_t reference(uint32_t a,uint32_t b,unsigned width)
{
    uint32_t mask=width==32u?UINT32_MAX:((UINT32_C(1)<<width)-1u);
    unsigned different=0u;uint32_t bits=(a^b)&mask;
    while(bits){bits&=bits-1u;++different;}
    uint32_t num=(uint32_t)(width-different)*65536u;
    uint32_t q=num/width,r=num%width;
    if(r>width-r||(r==width-r&&(q&1u)))++q;
    return q;
}
static int check(uint32_t a,uint32_t b,unsigned width)
{
    uint32_t x=0u,y=0u;
    return pc_hamming_similarity_q_experiment(a,b,width,&x)&&
           pc_hamming_similarity_q(a,b,width,&y)&&x==y&&x==reference(a,b,width);
}
static uint32_t state=UINT32_C(0x1124abcd);
static uint32_t next_u32(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}

int main(void)
{
    uint32_t out=77u;
    assert(!pc_hamming_similarity_q_experiment(0u,0u,0u,&out)&&out==77u);
    assert(!pc_hamming_similarity_q_experiment(0u,0u,33u,&out)&&out==77u);
    assert(!pc_hamming_similarity_q_experiment(0u,0u,1u,NULL));
    assert(check(0u,0u,1u)&&check(0u,1u,1u));
    assert(check(0u,UINT32_MAX,32u)&&check(UINT32_MAX,0u,32u));
    assert(check(UINT32_C(0x12345678),UINT32_C(0x87654321),32u));
    assert(check(UINT32_C(0xFFFFFFF0),0u,4u)); /* high bits outside width are ignored */
    for(uint32_t a=0u;a<256u;++a)for(uint32_t b=0u;b<256u;++b)assert(check(a,b,8u));
    for(unsigned i=0u;i<100000u;++i){uint32_t a=next_u32(),b=next_u32();unsigned width=1u+(next_u32()%32u);assert(check(a,b,width));}
    puts("PASS Hamming similarity exhaustive 8-bit pairs, boundaries, and 100000 seeded full-width cases");
    return 0;
}
