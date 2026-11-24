#include <bitvanta/byte_xor_u32.h>
uint8_t bitvanta_byte_xor_u32(uint32_t value){return (uint8_t)(value^(value>>8)^(value>>16)^(value>>24));}
