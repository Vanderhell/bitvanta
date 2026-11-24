#include <bitvanta/bitplane_insert_u32.h>
#include <stddef.h>
bool bitvanta_bitplane_insert_u32(uint32_t words[32], uint8_t plane,
                            uint32_t plane_bits)
{
    unsigned i;uint32_t mask;
    if(words==NULL||plane>31u)return false;
    mask=UINT32_C(1)<<plane;
    for(i=0u;i<32u;++i){if((plane_bits>>i)&1u)words[i]|=mask;else words[i]&=~mask;}
    return true;
}
