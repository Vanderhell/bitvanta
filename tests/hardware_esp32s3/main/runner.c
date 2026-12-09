#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_8(void);
static int invoke_8(void) { return hw_test_8(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
int hw_test_10(void);
static int invoke_10(void) { return hw_test_10(); }
int hw_test_11(void);
static int invoke_11(void) { return hw_test_11(); }
int hw_test_12(void);
static int invoke_12(void) { return hw_test_12(); }
int hw_test_13(void);
static int invoke_13(void) { return hw_test_13(); }
int hw_test_14(void);
static int invoke_14(void) { return hw_test_14(); }
int hw_test_15(void);
static int invoke_15(void) { return hw_test_15(); }
int hw_test_16(void);
static int invoke_16(void) { return hw_test_16(); }
int hw_test_17(void);
static int invoke_17(void) { return hw_test_17(); }
int hw_test_18(void);
static int invoke_18(void) { return hw_test_18(); }
int hw_test_19(void);
static int invoke_19(void) { return hw_test_19(); }
int hw_test_20(void);
static int invoke_20(void) { return hw_test_20(); }
int hw_test_21(void);
static int invoke_21(void) { return hw_test_21(); }
int hw_test_22(void);
static int invoke_22(void) { return hw_test_22(); }
int hw_test_23(void);
static int invoke_23(void) { return hw_test_23(); }
int hw_test_24(void);
static int invoke_24(void) { return hw_test_24(); }
int hw_test_25(void);
static int invoke_25(void) { return hw_test_25(); }
int hw_test_26(void);
static int invoke_26(void) { return hw_test_26(); }
int hw_test_27(void);
static int invoke_27(void) { return hw_test_27(); }
static const hw_test_case tests[] = {
  { "0087_mask-first-run-u32_test_basic", invoke_0 },
  { "0088_mask-longest-run-u32_test_basic", invoke_1 },
  { "0146_xorshift16_test_exhaustive", invoke_2 },
  { "0148_xorshift64_test_basic", invoke_3 },
  { "0149_xorshift-star32_test_basic", invoke_4 },
  { "0155_permute-xor-rotate-u32_test_matrix", invoke_5 },
  { "0158_bitreversal-index-u32_test_basic", invoke_6 },
  { "0473_prbs7-step_test_prbs7", invoke_7 },
  { "0474_prbs15-step_test_prbs15", invoke_8 },
  { "0475_prbs31-step_test_prbs31", invoke_9 },
  { "0629_permutation-parity-u32_experiment", invoke_10 },
  { "0953_bitplane-extract-u32_test_bitplane_extract", invoke_11 },
  { "0954_bitplane-insert-u32_test_bitplane_insert", invoke_12 },
  { "0958_block-bitwidth-u32_test_bitwidth", invoke_13 },
  { "1685_bitset-find-first-zero-u32_test_find_first_zero_u32", invoke_14 },
  { "1686_bitset-find-first-one-u32_test_find_first_one_u32", invoke_15 },
  { "1830_compare-swap-u32_test_compare_swap", invoke_16 },
  { "1931_distance-hamming-bytes-u32_test_c", invoke_17 },
  { "1983_nibble-sum-u32_test_c", invoke_18 },
  { "1984_byte-sum-u32_test_c", invoke_19 },
  { "1985_byte-xor-u32_test_c", invoke_20 },
  { "2193_bitstuff-count-u32_differential", invoke_21 },
  { "2206_bitstuff-needed-u32_differential", invoke_22 },
  { "2208_bitstuff-remove-count-u32_differential", invoke_23 },
  { "3263_cdc-gray-pointer-encode-u32_differential", invoke_24 },
  { "3264_cdc-gray-pointer-decode-u32_differential", invoke_25 },
  { "bitvanta_missing_apis", invoke_26 },
  { "bit_insert_watchdog_differential", invoke_27 },
};
void app_main(void) {
  unsigned passed=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  for (unsigned i=0u; i<total; ++i) {
    printf("HW_RUNNING|index=%u|test=%s\n",i+1u,tests[i].name);
    fflush(stdout);
    const int rc=tests[i].run();
    if (rc==0) { ++passed; printf("HW_TEST_PASS|index=%u\n",i+1u); fflush(stdout); }
    else printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc);
  }
  if (passed==total) printf("BITVANTA_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("_HW_FAIL|passed=%u/%u\n",passed,total);
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
