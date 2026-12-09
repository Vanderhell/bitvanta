set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/0087_mask-first-run-u32_test_basic.c"
"${ROOT}/tests/0088_mask-longest-run-u32_test_basic.c"
"${ROOT}/tests/0146_xorshift16_test_exhaustive.c"
"${ROOT}/tests/0148_xorshift64_test_basic.c"
"${ROOT}/tests/0149_xorshift-star32_test_basic.c"
"${ROOT}/tests/0155_permute-xor-rotate-u32_test_matrix.c"
"${ROOT}/tests/0158_bitreversal-index-u32_test_basic.c"
"${ROOT}/tests/0473_prbs7-step_test_prbs7.c"
"${ROOT}/tests/0474_prbs15-step_test_prbs15.c"
"${ROOT}/tests/0475_prbs31-step_test_prbs31.c"
"${ROOT}/tests/0629_permutation-parity-u32_experiment.c"
"${ROOT}/tests/0953_bitplane-extract-u32_test_bitplane_extract.c"
"${ROOT}/tests/0954_bitplane-insert-u32_test_bitplane_insert.c"
"${ROOT}/tests/0958_block-bitwidth-u32_test_bitwidth.c"
"${ROOT}/tests/1685_bitset-find-first-zero-u32_test_find_first_zero_u32.c"
"${ROOT}/tests/1686_bitset-find-first-one-u32_test_find_first_one_u32.c"
"${ROOT}/tests/1830_compare-swap-u32_test_compare_swap.c"
"${ROOT}/tests/1931_distance-hamming-bytes-u32_test_c.c"
"${ROOT}/tests/1983_nibble-sum-u32_test_c.c"
"${ROOT}/tests/1984_byte-sum-u32_test_c.c"
"${ROOT}/tests/1985_byte-xor-u32_test_c.c"
"${ROOT}/tests/2193_bitstuff-count-u32_differential.c"
"${ROOT}/tests/2206_bitstuff-needed-u32_differential.c"
"${ROOT}/tests/2208_bitstuff-remove-count-u32_differential.c"
"${ROOT}/tests/3263_cdc-gray-pointer-encode-u32_differential.c"
"${ROOT}/tests/3264_cdc-gray-pointer-decode-u32_differential.c"
"${ROOT}/tests/bitvanta_missing_apis.c"
"${ROOT}/tests/bit_insert_watchdog_differential.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/bit_insert_u64.c"
"${ROOT}/src/bit_transition.c"
"${ROOT}/src/bitplane_extract_u32.c"
"${ROOT}/src/bitplane_insert_u32.c"
"${ROOT}/src/bitreversal_index_u32.c"
"${ROOT}/src/bitset_find_first_one_u32.c"
"${ROOT}/src/bitset_find_first_zero_u32.c"
"${ROOT}/src/bitstuff_count_u32.c"
"${ROOT}/src/bitstuff_needed_u32.c"
"${ROOT}/src/bitstuff_remove_count_u32.c"
"${ROOT}/src/block_bitwidth_u32.c"
"${ROOT}/src/byte_sum_u32.c"
"${ROOT}/src/byte_xor_u32.c"
"${ROOT}/src/cdc_gray_pointer_decode_u32.c"
"${ROOT}/src/cdc_gray_pointer_encode_u32.c"
"${ROOT}/src/compare_swap_u32.c"
"${ROOT}/src/distance_hamming_bytes_u32.c"
"${ROOT}/src/hamming_similarity.c"
"${ROOT}/src/mask_first_run_u32.c"
"${ROOT}/src/mask_longest_run_u32.c"
"${ROOT}/src/nibble_sum_u32.c"
"${ROOT}/src/permutation_parity_u32.c"
"${ROOT}/src/permute_xor_rotate_u32.c"
"${ROOT}/src/prbs15_step.c"
"${ROOT}/src/prbs31_step.c"
"${ROOT}/src/prbs7_step.c"
"${ROOT}/src/watchdog_task_missing_mask_u32.c"
"${ROOT}/src/xorshift_star32.c"
"${ROOT}/src/xorshift16.c"
"${ROOT}/src/xorshift64.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/0087_mask-first-run-u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/0088_mask-longest-run-u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/0146_xorshift16_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/0148_xorshift64_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/0149_xorshift-star32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/0155_permute-xor-rotate-u32_test_matrix.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/0158_bitreversal-index-u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/0473_prbs7-step_test_prbs7.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/0474_prbs15-step_test_prbs15.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/0475_prbs31-step_test_prbs31.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/0629_permutation-parity-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/0953_bitplane-extract-u32_test_bitplane_extract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/0954_bitplane-insert-u32_test_bitplane_insert.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/0958_block-bitwidth-u32_test_bitwidth.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/1685_bitset-find-first-zero-u32_test_find_first_zero_u32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/1686_bitset-find-first-one-u32_test_find_first_one_u32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/1830_compare-swap-u32_test_compare_swap.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
set_source_files_properties("${ROOT}/tests/1931_distance-hamming-bytes-u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_17)
set_source_files_properties("${ROOT}/tests/1983_nibble-sum-u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_18)
set_source_files_properties("${ROOT}/tests/1984_byte-sum-u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_19)
set_source_files_properties("${ROOT}/tests/1985_byte-xor-u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_20)
set_source_files_properties("${ROOT}/tests/2193_bitstuff-count-u32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_21)
set_source_files_properties("${ROOT}/tests/2206_bitstuff-needed-u32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_22)
set_source_files_properties("${ROOT}/tests/2208_bitstuff-remove-count-u32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_23)
set_source_files_properties("${ROOT}/tests/3263_cdc-gray-pointer-encode-u32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_24)
set_source_files_properties("${ROOT}/tests/3264_cdc-gray-pointer-decode-u32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_25)
set_source_files_properties("${ROOT}/tests/bitvanta_missing_apis.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_26)
set_source_files_properties("${ROOT}/tests/bit_insert_watchdog_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_27)
