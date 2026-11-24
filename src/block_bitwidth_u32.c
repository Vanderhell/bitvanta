#include <bitvanta/block_bitwidth_u32.h>
#include <stddef.h>
bool bitvanta_block_bitwidth_u32(const uint32_t *values,size_t count,uint8_t *width)
{
    uint32_t maximum=0u;uint8_t n=0u;size_t i;
    if(values==NULL||width==NULL||count==0u)return false;
    for(i=0u;i<count;++i)if(values[i]>maximum)maximum=values[i];
    while(maximum!=0u){++n;maximum>>=1;}
    *width=n;return true;
}
