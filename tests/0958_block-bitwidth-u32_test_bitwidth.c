#include <bitvanta/block_bitwidth_u32.h>
#include <assert.h>
#include <stdint.h>
#include <limits.h>
int main(void){uint32_t a[]={0u,0u,0u},b[]={0u,1u,2u,3u},c[]={UINT32_MAX};uint8_t w=99u;assert(bitvanta_block_bitwidth_u32(a,3,&w)&&w==0u);assert(bitvanta_block_bitwidth_u32(b,4,&w)&&w==2u);assert(bitvanta_block_bitwidth_u32(c,1,&w)&&w==32u);assert(!bitvanta_block_bitwidth_u32(a,0,&w)&&w==32u);assert(!bitvanta_block_bitwidth_u32(0,1,&w)&&w==32u);assert(!bitvanta_block_bitwidth_u32(a,3,0));return 0;}
