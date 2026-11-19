#ifndef RM_EXPERIMENT_PRBS15_STEP_H
#define RM_EXPERIMENT_PRBS15_STEP_H
#include <stdbool.h>
#include <stdint.h>
/* PRBS15 Fibonacci LFSR x^15+x^14+1; output old state bit 14, shift left.
 * State must be nonzero and fit 15 bits; writable objects must not overlap.
 */
bool pc_experiment_prbs15_step(uint16_t *state, uint8_t *output_bit);
#endif
