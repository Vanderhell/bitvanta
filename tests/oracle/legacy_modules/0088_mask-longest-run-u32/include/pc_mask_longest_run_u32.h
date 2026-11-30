#ifndef RM_MASK_LONGEST_RUN_U32_H
#define RM_MASK_LONGEST_RUN_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Return the longest run of ones; ties select the least-significant run. */
bool pc_mask_longest_run_u32(uint32_t mask, uint8_t *first_bit, uint8_t *width);
#endif
