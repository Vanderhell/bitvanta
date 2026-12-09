# Performance

## ESP32-S3 validation run (2026-12-08)

All 28 enabled Bitvanta direct test programs passed on ESP32-S3 rev v0.2 at 240 MHz. The image was built using ESP-IDF 5.5.1, Xtensa GCC 14.2.0, and `-O3`.

API cycle observations and linked production-source flash/static RAM contributions are reported in the profile section below. Stack usage was not measured. The complete validation firmware image was 204,320 bytes, including ESP-IDF runtime and test harness.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **1977 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `30` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `bitvanta_bit_insert_u64` | 304166 | 94 | 48 | 1960 |
| `bitvanta_bitplane_extract_u32` | 201029 | 339 | 41 | 1775 |
| `bitvanta_bitplane_insert_u32` | 100002 | 365 | 37 | 1801 |
| `bitvanta_bitreversal_index_u32` | 262151 | 154 | 43 | 1623 |
| `bitvanta_bitset_find_first_one_u32` | 1065538 | 51 | 39 | 1519 |
| `bitvanta_bitset_find_first_zero_u32` | 1065538 | 50 | 38 | 1494 |
| `bitvanta_bitstuff_count_u32` | 1131074 | 3828 | 41 | 9927 |
| `bitvanta_bitstuff_needed_u32` | 1131073 | 43 | 36 | 1478 |
| `bitvanta_bitstuff_remove_count_u32` | 1131074 | 4008 | 50 | 10348 |
| `bitvanta_block_bitwidth_u32` | 100038 | 948 | 41 | 3242 |
| `bitvanta_byte_sum_u32` | 101025 | 38 | 38 | 275 |
| `bitvanta_byte_xor_u32` | 101025 | 32 | 32 | 225 |
| `bitvanta_cdc_gray_pointer_decode_u32` | 1065536 | 40 | 40 | 494 |
| `bitvanta_cdc_gray_pointer_encode_u32` | 1131075 | 32 | 32 | 49 |
| `bitvanta_compare_swap_u32` | 265539 | 44 | 41 | 1510 |
| `bitvanta_distance_hamming_bytes_u32` | 280303 | 213 | 37 | 1918 |
| `bitvanta_hamming_similarity_q` | 100003 | 287 | 41 | 1992 |
| `bitvanta_mask_first_run_u32` | 7 | 292 | 44 | 1436 |
| `bitvanta_mask_longest_run_u32` | 5 | 404 | 44 | 1478 |
| `bitvanta_nibble_sum_u32` | 100129 | 48 | 48 | 1483 |
| `bitvanta_pattern_bit_transition` | 100000 | 54 | 54 | 1432 |
| `bitvanta_permutation_parity_u32` | 46239 | 310 | 44 | 1751 |
| `bitvanta_permute_xor_rotate_u32` | 32770 | 414 | 413 | 1877 |
| `bitvanta_prbs15_step` | 1015780 | 57 | 45 | 1430 |
| `bitvanta_prbs31_step` | 1000004 | 57 | 45 | 1428 |
| `bitvanta_prbs7_step` | 1000128 | 61 | 47 | 1488 |
| `bitvanta_watchdog_task_missing_mask_u32` | 200038 | 33 | 33 | 61 |
| `bitvanta_xorshift16` | 131072 | 39 | 39 | 448 |
| `bitvanta_xorshift64` | 4 | 191 | 45 | 628 |
| `bitvanta_xorshift_star32` | 65537 | 43 | 43 | 215 |
