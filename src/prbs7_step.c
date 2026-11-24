#include <bitvanta/prbs7_step.h>
#include <stddef.h>

bool bitvanta_experiment_prbs7_step(uint8_t *state, uint8_t *output_bit)
{
    uint8_t current, feedback;
    if (state == NULL || output_bit == NULL || state == output_bit) return false;
    current = *state;
    if (current == 0u || current > UINT8_C(0x7f)) return false;
    feedback = (uint8_t)(((current >> 6u) ^ (current >> 5u)) & 1u);
    *output_bit = (uint8_t)((current >> 6u) & 1u);
    *state = (uint8_t)(((current << 1u) & UINT8_C(0x7f)) | feedback);
    return true;
}
