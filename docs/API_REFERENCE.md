# Bitvanta API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **30**. Candidate source packages assigned: **31**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_bit_insert_u64`

- Header: `include/pc_bit_insert_u64.h`
- Declaration: `bool pc_bit_insert_u64(uint64_t value, uint8_t first_bit, uint8_t last_bit, uint64_t field, uint64_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4292_bit-insert-u64_pc_bit_insert_u64.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bitplane_extract_u32`

- Header: `include/pc_bitplane_extract_u32.h`
- Declaration: `bool pc_bitplane_extract_u32(const uint32_t words[32], uint8_t plane, uint32_t *plane_bits);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0953_bitplane-extract-u32_pc_bitplane_extract_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bitplane_insert_u32`

- Header: `include/pc_bitplane_insert_u32.h`
- Declaration: `bool pc_bitplane_insert_u32(uint32_t words[32], uint8_t plane, uint32_t plane_bits);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0954_bitplane-insert-u32_pc_bitplane_insert_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bitreversal_index_u32`

- Header: `include/pc_bitreversal_index_u32.h`
- Declaration: `bool pc_bitreversal_index_u32(uint32_t index, uint8_t width, uint32_t *reversed);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0158_bitreversal-index-u32_pc_bitreversal_index_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bitset_find_first_one_u32`

- Header: `include/pc_bitset_find_first_one_u32.h`
- Declaration: `bool pc_bitset_find_first_one_u32(uint32_t word, uint32_t *index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1686_bitset-find-first-one-u32_pc_bitset_find_first_one_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bitset_find_first_zero_u32`

- Header: `include/pc_bitset_find_first_zero_u32.h`
- Declaration: `bool pc_bitset_find_first_zero_u32(uint32_t word, uint32_t *index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1685_bitset-find-first-zero-u32_pc_bitset_find_first_zero_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bitstuff_count_u32`

- Header: `include/pc_bitstuff_count_u32.h`
- Declaration: `bool pc_bitstuff_count_u32(const uint8_t *data, size_t bit_length, uint32_t *inserted_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2193_bitstuff-count-u32_pc_bitstuff_count_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bitstuff_needed_u32`

- Header: `include/pc_bitstuff_needed_u32.h`
- Declaration: `bool pc_bitstuff_needed_u32(uint32_t input_bits, uint32_t *max_inserted_bits);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2206_bitstuff-needed-u32_pc_bitstuff_needed_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bitstuff_remove_count_u32`

- Header: `include/pc_bitstuff_remove_count_u32.h`
- Declaration: `bool pc_bitstuff_remove_count_u32(const uint8_t *data, size_t bit_length, uint32_t *removed_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2208_bitstuff-remove-count-u32_pc_bitstuff_remove_count_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_block_bitwidth_u32`

- Header: `include/pc_block_bitwidth_u32.h`
- Declaration: `bool pc_block_bitwidth_u32(const uint32_t *values,size_t count,uint8_t *width);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0958_block-bitwidth-u32_pc_block_bitwidth_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_byte_sum_u32`

- Header: `include/pc_byte_sum_u32.h`
- Declaration: `uint16_t pc_byte_sum_u32(uint32_t value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1984_byte-sum-u32_pc_byte_sum_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_byte_xor_u32`

- Header: `include/pc_byte_xor_u32.h`
- Declaration: `uint8_t pc_byte_xor_u32(uint32_t value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1985_byte-xor-u32_pc_byte_xor_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cdc_gray_pointer_decode_u32`

- Header: `include/pc_cdc_gray_pointer_decode_u32.h`
- Declaration: `uint32_t pc_cdc_gray_pointer_decode_u32(uint32_t gray_pointer);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3264_cdc-gray-pointer-decode-u32_pc_cdc_gray_pointer_decode_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cdc_gray_pointer_encode_u32`

- Header: `include/pc_cdc_gray_pointer_encode_u32.h`
- Declaration: `uint32_t pc_cdc_gray_pointer_encode_u32(uint32_t binary_pointer);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3263_cdc-gray-pointer-encode-u32_pc_cdc_gray_pointer_encode_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_compare_swap_u32`

- Header: `include/compare_swap_u32.h`
- Declaration: `bool pc_compare_swap_u32(uint32_t values[2]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1830_compare-swap-u32_pc_compare_swap_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_distance_hamming_bytes_u32`

- Header: `include/pc_distance_hamming_bytes_u32.h`
- Declaration: `bool pc_distance_hamming_bytes_u32(const uint8_t *a, const uint8_t *b, uint32_t length, uint32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1931_distance-hamming-bytes-u32_pc_distance_hamming_bytes_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_prbs15_step`

- Header: `include/pc_prbs15_step.h`
- Declaration: `bool pc_experiment_prbs15_step(uint16_t *state, uint8_t *output_bit);`
- Header description: PRBS15 Fibonacci LFSR x^15+x^14+1; output old state bit 14, shift left. State must be nonzero and fit 15 bits; writable objects must not overlap.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0474_prbs15-step_pc_prbs15_step.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_prbs31_step`

- Header: `include/pc_prbs31_step.h`
- Declaration: `bool pc_experiment_prbs31_step(uint32_t *state, uint8_t *output_bit);`
- Header description: PRBS31 Fibonacci LFSR x^31+x^28+1; output old state bit 30, shift left. State must be nonzero and fit 31 bits; writable objects must not overlap.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0475_prbs31-step_pc_prbs31_step.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_prbs7_step`

- Header: `include/pc_prbs7_step.h`
- Declaration: `bool pc_experiment_prbs7_step(uint8_t *state, uint8_t *output_bit);`
- Header description: PRBS7 Fibonacci LFSR x^7+x^6+1; output old state bit 6, shift left. State must be nonzero and fit 7 bits; invalid calls preserve both bytes.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0473_prbs7-step_pc_prbs7_step.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_hamming_similarity_q_experiment`

- Header: `include/pc_hamming_similarity.h`
- Declaration: `bool pc_hamming_similarity_q_experiment(uint32_t a,uint32_t b,unsigned bit_count,uint32_t *similarity_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1124_hamming-similarity-q_pc_hamming_similarity.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_mask_first_run_u32`

- Header: `include/pc_mask_first_run_u32.h`
- Declaration: `bool pc_mask_first_run_u32(uint32_t mask, uint8_t *first_bit, uint8_t *width);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0087_mask-first-run-u32_pc_mask_first_run_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_mask_longest_run_u32`

- Header: `include/pc_mask_longest_run_u32.h`
- Declaration: `bool pc_mask_longest_run_u32(uint32_t mask, uint8_t *first_bit, uint8_t *width);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0088_mask-longest-run-u32_pc_mask_longest_run_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_nibble_sum_u32`

- Header: `include/pc_nibble_sum_u32.h`
- Declaration: `uint8_t pc_nibble_sum_u32(uint32_t value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1983_nibble-sum-u32_pc_nibble_sum_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pattern_bit_transition_experiment`

- Header: `include/pc_bit_transition.h`
- Declaration: `uint8_t pc_pattern_bit_transition_experiment(uint32_t pattern);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1159_pattern-bit-transition-u32_pc_bit_transition.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_permutation_parity_u32`

- Header: `include/pc_permutation_parity_u32.h`
- Declaration: `bool pc_permutation_parity_u32(const uint32_t *permutation, size_t length, uint8_t *parity);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0629_permutation-parity-u32_pc_permutation_parity_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_permute_xor_rotate_u32`

- Header: `include/pc_permute_xor_rotate_u32.h`
- Declaration: `uint32_t pc_permute_xor_rotate_u32(uint32_t value, uint8_t rotation_a, uint8_t rotation_b);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0155_permute-xor-rotate-u32_pc_permute_xor_rotate_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_watchdog_task_missing_mask_u32`

- Header: `include/pc_watchdog_task_missing_mask_u32.h`
- Declaration: `uint32_t pc_watchdog_task_missing_mask_u32(uint32_t required_mask, uint32_t alive_mask);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2471_watchdog-task-missing-mask-u32_pc_watchdog_task_missing_mask_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_xorshift16`

- Header: `include/pc_xorshift16.h`
- Declaration: `uint16_t pc_xorshift16(uint16_t state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0146_xorshift16_pc_xorshift16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_xorshift64`

- Header: `include/pc_xorshift64.h`
- Declaration: `uint64_t pc_xorshift64(uint64_t state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0148_xorshift64_pc_xorshift64.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_xorshift_star32`

- Header: `include/pc_xorshift_star32.h`
- Declaration: `pc_xorshift_star32_result pc_xorshift_star32(uint32_t state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0149_xorshift-star32_pc_xorshift_star32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.
