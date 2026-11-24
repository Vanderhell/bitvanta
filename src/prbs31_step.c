#include <bitvanta/prbs31_step.h>
#include <stddef.h>

bool bitvanta_experiment_prbs31_step(uint32_t *state, uint8_t *output_bit)
{
    uint32_t current;
    uint8_t feedback;
    if (state == NULL || output_bit == NULL) return false;
    current = *state;
    if (current == 0u || current > UINT32_C(0x7fffffff)) return false;
    feedback = (uint8_t)(((current >> 30u) ^ (current >> 27u)) & 1u);
    *output_bit = (uint8_t)((current >> 30u) & 1u);
    *state = ((current << 1u) & UINT32_C(0x7fffffff)) | feedback;
    return true;
}
