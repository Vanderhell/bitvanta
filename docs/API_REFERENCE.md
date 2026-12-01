# API reference

This reference lists all 30 callable public declarations in `include/bitvanta/`. Each header is self-contained. The declaration and adjacent header comments are the contract source; where a header does not specify a detail, this document does not infer a guarantee.

## `bitvanta_bit_insert_u64`

- Header: [`bit_insert_u64.h`](../include/bitvanta/bit_insert_u64.h)
- Purpose: Replace inclusive range [first_bit,last_bit] with right-aligned field. Reject invalid bounds, null output, or an oversized field atomically.
- Declaration: `bool bitvanta_bit_insert_u64(uint64_t value, uint8_t first_bit, uint8_t last_bit, uint64_t field, uint64_t *result);`
- Test status: `tests/bit_insert_watchdog_differential.c` directly tests this API using a per-bit reference, all 2,080 valid ranges, invalid-width/output-preservation cases, and 100,000 fixed-seed inputs. This is not exhaustive over all 64-bit values.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_pattern_bit_transition`

- Header: [`bit_transition.h`](../include/bitvanta/bit_transition.h)
- Purpose: Count adjacent transitions between bit positions 0..30; bit 31 is not compared cyclically with bit 0.
- Declaration: `uint8_t bitvanta_pattern_bit_transition(uint32_t pattern);`
- Result range: 0..31; no invalid input or failure case.
- Test status: 100,000 fixed-seed uint32 patterns are checked against an independent adjacent-bit reference, plus boundary patterns.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_bitplane_extract_u32`

- Header: [`bitplane_extract_u32.h`](../include/bitvanta/bitplane_extract_u32.h)
- Purpose: See the public declaration and implementation for parameter and failure semantics.
- Declaration: `bool bitvanta_bitplane_extract_u32(const uint32_t words[32], uint8_t plane, uint32_t *plane_bits);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_bitplane_insert_u32`

- Header: [`bitplane_insert_u32.h`](../include/bitvanta/bitplane_insert_u32.h)
- Purpose: See the public declaration and implementation for parameter and failure semantics.
- Declaration: `bool bitvanta_bitplane_insert_u32(uint32_t words[32], uint8_t plane, uint32_t plane_bits);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_bitreversal_index_u32`

- Header: [`bitreversal_index_u32.h`](../include/bitvanta/bitreversal_index_u32.h)
- Purpose: Reverse the low width bits of index. Requires width <= 32 and index < 2^width.
- Declaration: `bool bitvanta_bitreversal_index_u32(uint32_t index, uint8_t width, uint32_t *reversed);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_bitset_find_first_one_u32`

- Header: [`bitset_find_first_one_u32.h`](../include/bitvanta/bitset_find_first_one_u32.h)
- Purpose: Find least-indexed set bit. False for null output or zero word.
- Declaration: `bool bitvanta_bitset_find_first_one_u32(uint32_t word, uint32_t *index);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_bitset_find_first_zero_u32`

- Header: [`bitset_find_first_zero_u32.h`](../include/bitvanta/bitset_find_first_zero_u32.h)
- Purpose: Find the least-indexed zero bit. False for null output or all-one word.
- Declaration: `bool bitvanta_bitset_find_first_zero_u32(uint32_t word, uint32_t *index);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_bitstuff_count_u32`

- Header: [`bitstuff_count_u32.h`](../include/bitvanta/bitstuff_count_u32.h)
- Purpose: See the public declaration and implementation for parameter and failure semantics.
- Declaration: `bool bitvanta_bitstuff_count_u32(const uint8_t *data, size_t bit_length, uint32_t *inserted_count);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_bitstuff_needed_u32`

- Header: [`bitstuff_needed_u32.h`](../include/bitvanta/bitstuff_needed_u32.h)
- Purpose: See the public declaration and implementation for parameter and failure semantics.
- Declaration: `bool bitvanta_bitstuff_needed_u32(uint32_t input_bits, uint32_t *max_inserted_bits);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_bitstuff_remove_count_u32`

- Header: [`bitstuff_remove_count_u32.h`](../include/bitvanta/bitstuff_remove_count_u32.h)
- Purpose: See the public declaration and implementation for parameter and failure semantics.
- Declaration: `bool bitvanta_bitstuff_remove_count_u32(const uint8_t *data, size_t bit_length, uint32_t *removed_count);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_block_bitwidth_u32`

- Header: [`block_bitwidth_u32.h`](../include/bitvanta/block_bitwidth_u32.h)
- Purpose: See the public declaration and implementation for parameter and failure semantics.
- Declaration: `bool bitvanta_block_bitwidth_u32(const uint32_t *values,size_t count,uint8_t *width);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_byte_sum_u32`

- Header: [`byte_sum_u32.h`](../include/bitvanta/byte_sum_u32.h)
- Purpose: Sum the four octets of one uint32 value; result range is 0..1020.
- Declaration: `uint16_t bitvanta_byte_sum_u32(uint32_t value);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_byte_xor_u32`

- Header: [`byte_xor_u32.h`](../include/bitvanta/byte_xor_u32.h)
- Purpose: XOR the four octets of one uint32 value.
- Declaration: `uint8_t bitvanta_byte_xor_u32(uint32_t value);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_cdc_gray_pointer_decode_u32`

- Header: [`cdc_gray_pointer_decode_u32.h`](../include/bitvanta/cdc_gray_pointer_decode_u32.h)
- Purpose: Decode a uint32 reflected Gray value to binary. This does not perform CDC synchronization or validate how the Gray value was produced.
- Declaration: `uint32_t bitvanta_cdc_gray_pointer_decode_u32(uint32_t gray_pointer);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_cdc_gray_pointer_encode_u32`

- Header: [`cdc_gray_pointer_encode_u32.h`](../include/bitvanta/cdc_gray_pointer_encode_u32.h)
- Purpose: Encode a uint32 binary pointer as reflected Gray code. This transform alone does not perform clock-domain synchronization or make arbitrary sequences lossless; successive source pointer values must differ by +/-1.
- Declaration: `uint32_t bitvanta_cdc_gray_pointer_encode_u32(uint32_t binary_pointer);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_compare_swap_u32`

- Header: [`compare_swap_u32.h`](../include/bitvanta/compare_swap_u32.h)
- Purpose: See the public declaration and implementation for parameter and failure semantics.
- Declaration: `bool bitvanta_compare_swap_u32(uint32_t values[2]);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_distance_hamming_bytes_u32`

- Header: [`distance_hamming_bytes_u32.h`](../include/bitvanta/distance_hamming_bytes_u32.h)
- Purpose: Count unequal byte positions in two equal-length byte strings. A nonzero length requires both inputs; out is always required. Failure preserves out.
- Declaration: `bool bitvanta_distance_hamming_bytes_u32(const uint8_t *a, const uint8_t *b, uint32_t length, uint32_t *out);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_hamming_similarity_q`

- Header: [`hamming_similarity.h`](../include/bitvanta/hamming_similarity.h)
- Purpose: Return the fraction of matching low-order bits as Q16.16.
- Declaration: `bool bitvanta_hamming_similarity_q(uint32_t a,uint32_t b,unsigned bit_count,uint32_t *similarity_q16);`
- Valid `bit_count`: 1..32. Bits above the selected low-order range are ignored.
- Rounding: nearest-even for the exact ratio `(bit_count - popcount((a ^ b) & mask)) * 65536 / bit_count`.
- Failure: null output or invalid `bit_count` returns false and preserves the output.
- Test status: explicit invalid/boundary checks and 100,000 fixed-seed cases against an independent popcount/ratio reference.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_mask_first_run_u32`

- Header: [`mask_first_run_u32.h`](../include/bitvanta/mask_first_run_u32.h)
- Purpose: Return the least-significant run's bit index and width.
- Declaration: `bool bitvanta_mask_first_run_u32(uint32_t mask, uint8_t *first_bit, uint8_t *width);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_mask_longest_run_u32`

- Header: [`mask_longest_run_u32.h`](../include/bitvanta/mask_longest_run_u32.h)
- Purpose: Return the longest run of ones; ties select the least-significant run.
- Declaration: `bool bitvanta_mask_longest_run_u32(uint32_t mask, uint8_t *first_bit, uint8_t *width);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_nibble_sum_u32`

- Header: [`nibble_sum_u32.h`](../include/bitvanta/nibble_sum_u32.h)
- Purpose: Sum the eight base-16 digits of value; result range is 0..120.
- Declaration: `uint8_t bitvanta_nibble_sum_u32(uint32_t value);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_permutation_parity_u32`

- Header: [`permutation_parity_u32.h`](../include/bitvanta/permutation_parity_u32.h)
- Purpose: Return 0 for even and 1 for odd permutation of [0,length). Length is 1..32.
- Declaration: `bool bitvanta_permutation_parity_u32(const uint32_t *permutation, size_t length, uint8_t *parity);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_permute_xor_rotate_u32`

- Header: [`permute_xor_rotate_u32.h`](../include/bitvanta/permute_xor_rotate_u32.h)
- Purpose: Apply x ^ rotl32(x, rotation_a) ^ rotl32(x, rotation_b). Rotation values are reduced modulo 32; this map is always bijective.
- Declaration: `uint32_t bitvanta_permute_xor_rotate_u32(uint32_t value, uint8_t rotation_a, uint8_t rotation_b);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_prbs15_step`

- Header: [`prbs15_step.h`](../include/bitvanta/prbs15_step.h)
- Purpose: PRBS15 Fibonacci LFSR x^15+x^14+1; output old state bit 14, shift left. State must be nonzero and fit 15 bits; writable objects must not overlap.
- Declaration: `bool bitvanta_prbs15_step(uint16_t *state, uint8_t *output_bit);`
- Test status: direct sequence/period test performs 1,000,000 steps and verifies the 32767-state period.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_prbs31_step`

- Header: [`prbs31_step.h`](../include/bitvanta/prbs31_step.h)
- Purpose: PRBS31 Fibonacci LFSR x^31+x^28+1; output old state bit 30, shift left. State must be nonzero and fit 31 bits; writable objects must not overlap.
- Declaration: `bool bitvanta_prbs31_step(uint32_t *state, uint8_t *output_bit);`
- Test status: direct sequence test performs 1,000,000 steps and checks invalid zero-state preservation.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_prbs7_step`

- Header: [`prbs7_step.h`](../include/bitvanta/prbs7_step.h)
- Purpose: PRBS7 Fibonacci LFSR x^7+x^6+1; output old state bit 6, shift left. State must be nonzero and fit 7 bits; invalid calls preserve both bytes.
- Declaration: `bool bitvanta_prbs7_step(uint8_t *state, uint8_t *output_bit);`
- Test status: direct sequence/period test performs 1,000,000 steps and verifies the 127-state period.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_watchdog_task_missing_mask_u32`

- Header: [`watchdog_task_missing_mask_u32.h`](../include/bitvanta/watchdog_task_missing_mask_u32.h)
- Purpose: Return required task bits that are absent from alive_mask.
- Declaration: `uint32_t bitvanta_watchdog_task_missing_mask_u32(uint32_t required_mask, uint32_t alive_mask);`
- Test status: `tests/bit_insert_watchdog_differential.c` directly tests this API against a per-bit reference over boundary masks and 100,000 fixed-seed input pairs.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_xorshift16`

- Header: [`xorshift16.h`](../include/bitvanta/xorshift16.h)
- Purpose: One 16-bit xorshift-798 state transition; zero remains zero.
- Declaration: `uint16_t bitvanta_xorshift16(uint16_t state);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_xorshift64`

- Header: [`xorshift64.h`](../include/bitvanta/xorshift64.h)
- Purpose: One xorshift64 (13,7,17) transition; zero is a fixed point.
- Declaration: `uint64_t bitvanta_xorshift64(uint64_t state);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.

## `bitvanta_xorshift_star32`

- Header: [`xorshift_star32.h`](../include/bitvanta/xorshift_star32.h)
- Purpose: Advance xorshift32 (13,17,5), then multiply the output by odd constant 0x9E3779BB. Result state remains caller-owned.
- Declaration: `bitvanta_xorshift_star32_result bitvanta_xorshift_star32(uint32_t state);`
- Test status: directly referenced by maintained test sources; this inventory does not imply exhaustive semantic coverage.
- Hardware and per-API performance: NOT VERIFIED / NOT MEASURED.
