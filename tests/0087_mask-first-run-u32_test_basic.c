#include <bitvanta/mask_first_run_u32.h>
#include <stdint.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void){uint8_t first=77u,width=88u;
 CHECK(bitvanta_mask_first_run_u32(1u,&first,&width)&&first==0u&&width==1u);
 CHECK(bitvanta_mask_first_run_u32(0x0000a000u,&first,&width)&&first==13u&&width==1u);
 CHECK(bitvanta_mask_first_run_u32(0x0000003cu,&first,&width)&&first==2u&&width==4u);
 CHECK(bitvanta_mask_first_run_u32(UINT32_MAX,&first,&width)&&first==0u&&width==32u);
 first=77u;width=88u;CHECK(!bitvanta_mask_first_run_u32(0u,&first,&width)&&first==77u&&width==88u);
 CHECK(!bitvanta_mask_first_run_u32(1u,0,&width)&&first==77u&&width==88u);
 CHECK(!bitvanta_mask_first_run_u32(1u,&first,0)&&first==77u&&width==88u);
 return 0;}
