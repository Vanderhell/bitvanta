#ifndef RM_EXPERIMENT_PRBS31_STEP_H
#define RM_EXPERIMENT_PRBS31_STEP_H
#include <stdbool.h>
#include <stdint.h>
/* PRBS31 Fibonacci LFSR x^31+x^28+1; output old state bit 30, shift left.
 * State must be nonzero and fit 31 bits; writable objects must not overlap.
 */
bool pc_experiment_prbs31_step(uint32_t *state, uint8_t *output_bit);
#endif
