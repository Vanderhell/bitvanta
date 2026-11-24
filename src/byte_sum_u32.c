#include <bitvanta/byte_sum_u32.h>
uint16_t bitvanta_byte_sum_u32(uint32_t value){uint16_t sum=0u;unsigned i;for(i=0u;i<4u;++i){sum=(uint16_t)(sum+(uint16_t)(value&UINT32_C(0xff)));value>>=8;}return sum;}
