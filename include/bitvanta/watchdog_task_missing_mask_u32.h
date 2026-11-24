#ifndef BITVANTA_API_WATCHDOG_TASK_MISSING_MASK_U32_H
#define BITVANTA_API_WATCHDOG_TASK_MISSING_MASK_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return required task bits that are absent from alive_mask. */
uint32_t bitvanta_watchdog_task_missing_mask_u32(uint32_t required_mask,
                                           uint32_t alive_mask);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_WATCHDOG_TASK_MISSING_MASK_U32_H */
