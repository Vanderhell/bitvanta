# ESP32-S3 results: `rm_pattern_bit_transition_u32`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG; CPU set to 240 MHz.
- Production implementation compiled with Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa. Build, upload, flash verification, and execution passed.
- Harness image: 280,087 bytes flash; globals: 21,492 bytes, including Arduino runtime and USB transport.

## Differential campaign

Each of three independent reset sessions checked every 16-bit input value (65,536 cases) plus 20,000 deterministic seeded full-width `uint32_t` words. The independent Python oracle counts `(word XOR (word >> 1)) AND 0x7fffffff` using `int.bit_count`, equivalent to summing all 31 adjacent-bit XORs. All 256,608 device results matched. Host GCC additionally passed exhaustive low-16 coverage, one million seeded words, complement and reversal invariance, and equivalence to the sum of one-runs in the word and its complement.

| Reset run | Cases | Mean cycles/call | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 85,536 | 54.04 | 0.225 us | 3,622 |
| 2 | 85,536 | 53.10 | 0.221 us | 3,621 |
| 3 | 85,536 | 52.87 | 0.220 us | 3,621 |
| Total | 256,608 | 53.34 | 0.222 us | 3,622 |

The maximum is an observed outlier, not a WCET bound, and can include interrupt effects. The function is stateless, so long-run drift is inapplicable.

## Compiler, footprint, and benchmark

Strict GCC, GCC `-fanalyzer`, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa Arduino build/upload passed. Host GCC `-Os` production object text is 176 bytes and host stack report is 8 bytes; the latter is not an Xtensa measurement. On the available host, 10 million calls took 0.027 s for direct SWAR, 0.049 s for the composition of two existing run-count calls, and 0.389 s for a bit-loop reference.

## Embedded fit

Useful for transition density/run-boundary summaries of packed communication symbols, sampled line-code words, and diagnostic bit masks. It counts only the 31 internal boundaries of one word; use input-capture/timer data for physical edge timing or a streaming stateful detector when boundaries across word edges matter. A one-off local XOR/popcount is simple, while `rm_mask_count_runs_u32` answers the narrower set-run question.
