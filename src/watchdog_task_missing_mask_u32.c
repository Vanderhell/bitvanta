#include <bitvanta/watchdog_task_missing_mask_u32.h>

uint32_t bitvanta_watchdog_task_missing_mask_u32(uint32_t required_mask,
                                           uint32_t alive_mask)
{
    return required_mask & ~alive_mask;
}
