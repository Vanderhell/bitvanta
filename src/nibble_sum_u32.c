#include <bitvanta/nibble_sum_u32.h>
uint8_t bitvanta_nibble_sum_u32(uint32_t value){uint8_t sum=0u;unsigned i;for(i=0u;i<8u;++i){sum=(uint8_t)(sum+(uint8_t)(value&UINT32_C(0x0f)));value>>=4;}return sum;}
