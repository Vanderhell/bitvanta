#ifndef RM_EXPERIMENT_PRBS7_STEP_H
#define RM_EXPERIMENT_PRBS7_STEP_H
#include <stdbool.h>
#include <stdint.h>
/* PRBS7 Fibonacci LFSR x^7+x^6+1; output old state bit 6, shift left.
 * State must be nonzero and fit 7 bits; invalid calls preserve both bytes.
 */
bool pc_experiment_prbs7_step(uint8_t *state, uint8_t *output_bit);
#endif
