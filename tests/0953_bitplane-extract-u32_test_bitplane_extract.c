#include <bitvanta/bitplane_extract_u32.h>
#include <assert.h>
#include <stdint.h>
int main(void)
{
 uint32_t a[32],out;unsigned i,p;
 for(i=0;i<32;++i)for(p=0;p<32;++p){unsigned j;for(j=0;j<32;++j)a[j]=(j==i)?(UINT32_C(1)<<p):0u;assert(bitvanta_bitplane_extract_u32(a,(uint8_t)p,&out));assert(out==(UINT32_C(1)<<i));}
 for(i=0;i<32;++i){a[i]=UINT32_MAX;}
 assert(bitvanta_bitplane_extract_u32(a,31,&out)&&out==UINT32_MAX);
 for(i=0;i<32;++i){a[i]=0u;}
 assert(bitvanta_bitplane_extract_u32(a,0,&out)&&out==0u);
 out=123u;assert(!bitvanta_bitplane_extract_u32(a,32,&out)&&out==123u);
 assert(!bitvanta_bitplane_extract_u32(0,0,&out)&&out==123u);assert(!bitvanta_bitplane_extract_u32(a,0,0));return 0;
}
