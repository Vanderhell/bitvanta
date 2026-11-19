#ifndef RM_WATCHDOG_TASK_MISSING_MASK_U32_H
#define RM_WATCHDOG_TASK_MISSING_MASK_U32_H

#include <stdint.h>

/* Return required task bits that are absent from alive_mask. */
uint32_t pc_watchdog_task_missing_mask_u32(uint32_t required_mask,
                                           uint32_t alive_mask);

#endif
