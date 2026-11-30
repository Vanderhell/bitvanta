#ifndef RM_MASK_FIRST_RUN_U32_H
#define RM_MASK_FIRST_RUN_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Return the least-significant run's bit index and width. */
bool pc_mask_first_run_u32(uint32_t mask, uint8_t *first_bit, uint8_t *width);
#endif
