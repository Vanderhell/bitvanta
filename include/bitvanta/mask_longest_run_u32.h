#ifndef BITVANTA_API_MASK_LONGEST_RUN_U32_H
#define BITVANTA_API_MASK_LONGEST_RUN_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return the longest run of ones; ties select the least-significant run. */
bool bitvanta_mask_longest_run_u32(uint32_t mask, uint8_t *first_bit, uint8_t *width);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_MASK_LONGEST_RUN_U32_H */
