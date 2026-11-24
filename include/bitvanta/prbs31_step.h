#ifndef BITVANTA_API_PRBS31_STEP_H
#define BITVANTA_API_PRBS31_STEP_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* PRBS31 Fibonacci LFSR x^31+x^28+1; output old state bit 30, shift left.
 * State must be nonzero and fit 31 bits; writable objects must not overlap.
 */
bool bitvanta_experiment_prbs31_step(uint32_t *state, uint8_t *output_bit);

#ifdef __cplusplus
}
#endif

#endif /* BITVANTA_API_PRBS31_STEP_H */
