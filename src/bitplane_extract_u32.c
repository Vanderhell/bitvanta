#include <bitvanta/bitplane_extract_u32.h>
#include <stddef.h>
bool bitvanta_bitplane_extract_u32(const uint32_t words[32], uint8_t plane,
                             uint32_t *plane_bits)
{
    uint32_t out=0u;unsigned i;
    if(words==NULL||plane_bits==NULL||plane>31u)return false;
    for(i=0u;i<32u;++i)out|=((words[i]>>plane)&1u)<<i;
    *plane_bits=out;return true;
}
