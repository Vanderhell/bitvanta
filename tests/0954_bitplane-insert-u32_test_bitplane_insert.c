#include <bitvanta/bitplane_insert_u32.h>
#include <bitvanta/bitplane_extract_u32.h>
#include <assert.h>
#include <stdint.h>
int main(void){uint32_t a[32],before[32],bits,out;unsigned p,i;for(p=0;p<32;++p)for(bits=0;bits<UINT32_MAX;bits+=UINT32_C(0x11111111)){for(i=0;i<32;++i)a[i]=before[i]=(i*UINT32_C(0x9e3779b9))^UINT32_C(0xa5a55a5a);assert(bitvanta_bitplane_insert_u32(a,(uint8_t)p,bits));assert(bitvanta_bitplane_extract_u32(a,(uint8_t)p,&out)&&out==bits);for(i=0;i<32;++i)assert((a[i]&~(UINT32_C(1)<<p))==(before[i]&~(UINT32_C(1)<<p)));}for(i=0;i<32;++i)a[i]=i;assert(!bitvanta_bitplane_insert_u32(a,32,0));for(i=0;i<32;++i)assert(a[i]==i);assert(!bitvanta_bitplane_insert_u32(0,0,0));return 0;}
