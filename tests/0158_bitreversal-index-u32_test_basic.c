#include <bitvanta/bitreversal_index_u32.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(c) do { if (!(c)) { (void)fprintf(stderr, "CHECK failed at %s:%d: %s\n", __FILE__, __LINE__, #c); exit(EXIT_FAILURE); } } while (0)
#include <stdint.h>
int main(void) {
 uint32_t out=99u, x; uint8_t w;
 CHECK(bitvanta_bitreversal_index_u32(0u,0u,&out)&&out==0u);
 CHECK(!bitvanta_bitreversal_index_u32(1u,0u,&out)&&out==0u);
 CHECK(bitvanta_bitreversal_index_u32(1u,1u,&out)&&out==1u);
 CHECK(bitvanta_bitreversal_index_u32(1u,4u,&out)&&out==8u);
 CHECK(bitvanta_bitreversal_index_u32(13u,4u,&out)&&out==11u);
 CHECK(bitvanta_bitreversal_index_u32(UINT32_MAX,32u,&out)&&out==UINT32_MAX);
 CHECK(bitvanta_bitreversal_index_u32(1u,32u,&out)&&out==0x80000000u);
 out=77u; CHECK(!bitvanta_bitreversal_index_u32(0u,33u,&out)&&out==77u);
 CHECK(!bitvanta_bitreversal_index_u32(0u,4u,0));
 for(w=0;w<=16u;++w) { uint32_t n=(w==0u)?1u:(1u<<w); for(x=0;x<n;++x) { uint32_t y; CHECK(bitvanta_bitreversal_index_u32(x,w,&y)); CHECK(bitvanta_bitreversal_index_u32(y,w,&out)&&out==x); } }
 return 0;
}
