# ESP32-S3 device result: rm_block_bitwidth_u32

- **Status:** SPECIALIZED; isolated research implementation, no production API integration.
- **Board:** ESP32-S3 LX7, 240 MHz; Arduino-ESP32 3.3.10; COM36.
- **Contract tested:** `max(values).bit_length()` for nonempty uint32 arrays.
- **Device oracle:** independent Python arbitrary-precision `max().bit_length()`.
- **Coverage:** 6,160 arrays per run: 1,092 exhaustive length-1..6 arrays over {0,1,2}, directed zero/full-width and bit-boundary cases, and 5,000 seeded full-width arrays of lengths 1..64. Three runs passed (18,480 array results). Startup checks covered null/empty inputs, preserved output on invalid input, zero block and UINT32_MAX.
- **Compiler evidence:** host GCC, Clang 22, clang-cl and Xtensa GCC strict source compiles passed. Firmware compiled and flash hash verified; ASan/UBSan runtime unavailable in MinGW.
- **Runtime:** final max-scan implementation averaged 311 cycles per 32-value block (~1.30 us) in three runs, matching an equivalent no-inline/no-IPA max-scan API baseline (311 cycles). An initial OR-reduction version was slower (310 vs 119 cycles against an inlined max-scan baseline), so the implementation was changed and retested. The 119-cycle inline result is not a fair separately compiled API comparison.
- **Footprint:** firmware 310,304 bytes; globals 22,184 bytes; free heap at ready 352,636 bytes. These include the serial harness and Arduino runtime. Xtensa GCC `-Os -fstack-usage` reports 32 bytes for the function frame; primitive-only linked text was not isolated.
- **Interpretation:** suitable as a reusable checked helper for direct-value block packing; no target speedup over an equivalent local max-scan API was demonstrated. For range-coded blocks, compute width of max-min.
