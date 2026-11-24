#include <bitvanta/prbs15_step.h>
#include <stddef.h>

bool bitvanta_experiment_prbs15_step(uint16_t *state, uint8_t *output_bit)
{
    uint16_t current;
    uint8_t feedback;
    if (state == NULL || output_bit == NULL) return false;
    current = *state;
    if (current == 0u || current > UINT16_C(0x7fff)) return false;
    feedback = (uint8_t)(((current >> 14u) ^ (current >> 13u)) & 1u);
    *output_bit = (uint8_t)((current >> 14u) & 1u);
    *state = (uint16_t)(((current << 1u) & UINT16_C(0x7fff)) | feedback);
    return true;
}
