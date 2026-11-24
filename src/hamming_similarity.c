#include <bitvanta/hamming_similarity.h>
#include <stdbool.h>
#include <stdint.h>

static unsigned popcount32(uint32_t x)
{
    x=x-((x>>1u)&UINT32_C(0x55555555));
    x=(x&UINT32_C(0x33333333))+((x>>2u)&UINT32_C(0x33333333));
    x=(x+(x>>4u))&UINT32_C(0x0F0F0F0F);
    x+=x>>8u;x+=x>>16u;
    return (unsigned)(x&UINT32_C(0x3F));
}

bool bitvanta_hamming_similarity_q_experiment(uint32_t a,uint32_t b,unsigned bit_count,uint32_t *similarity_q16)
{
    uint32_t mask,mismatches,numerator,quotient,remainder;
    unsigned different;
    if(similarity_q16==0||bit_count==0u||bit_count>32u)return false;
    mask=bit_count==32u?UINT32_MAX:((UINT32_C(1)<<bit_count)-UINT32_C(1));
    mismatches=(a^b)&mask;
    different=popcount32(mismatches);
    if(bit_count==32u){*similarity_q16=(uint32_t)(32u-different)*UINT32_C(2048);return true;}
    numerator=(uint32_t)(bit_count-different)*UINT32_C(65536);
    quotient=numerator/(uint32_t)bit_count;
    remainder=numerator%(uint32_t)bit_count;
    if(remainder>(uint32_t)bit_count-remainder||
       (remainder==(uint32_t)bit_count-remainder&&(quotient&1u)!=0u))++quotient;
    *similarity_q16=quotient;
    return true;
}
