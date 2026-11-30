# ESP32-S3 results: `rm_hamming_similarity_q`

## Device and build

- Target: ESP32-S3, MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG, CPU set to 240 MHz.
- Production `src/rm_hamming_similarity_q.c` and its population-count dependency were compiled into a standalone test firmware with Arduino CLI 1.4.1 and ESP32 core 3.3.10; compile, upload, flash verification, and execution passed.
- Harness image: 280,235 bytes flash; globals: 21,500 bytes. These figures include Arduino runtime and USB transport.

## Oracle campaign

Each reset session sent 20,000 input triples `(a,b,bit_count)`. Cases include width-one and full-width extremes, high-bit masking, and seeded uniform 32-bit words with widths 1 through 32. Host Python independently computes the masked XOR population count with arbitrary-precision `int.bit_count`, then exact rational nearest/ties-to-even rounding. All 60,000 device results matched. The host candidate test additionally exhausts all 65,536 ordered byte pairs at width 8 and checks 100,000 seeded full-width triples.

| Reset run | Cases | Mean cycles/call | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 20,000 | 92.10 | 0.384 us | 3,029 |
| 2 | 20,000 | 92.63 | 0.386 us | 3,044 |
| 3 | 20,000 | 91.37 | 0.381 us | 3,042 |
| Total | 60,000 | 92.03 | 0.384 us | 3,044 |

The high maximum is an observed outlier and not a WCET guarantee; interrupts may affect cycle readings. The candidate has no state, so a long-run drift test is inapplicable.

## Compiler and cost evidence

Strict GCC candidate C test passed. Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa Arduino compilation passed. GCC host `-Os` object text was 232 bytes and host stack report was 64 bytes; these are not Xtensa measurements. A 10-million-call host comparison measured 0.049 s for the SWAR candidate and 0.134 s for a bit-at-a-time reference. Device timing is the relevant MCU measurement.

## Embedded use

This normalized bit-position agreement score is useful for compact protocol/status masks, configuration words, fingerprints, and fixed-width feature masks when every selected position has equal meaning and integer-only determinism is desired. It is not useful for sparse set membership, where Jaccard similarity better ignores shared zeroes, or for structured words whose fields have different semantic weights. For a one-off comparison, direct popcount and normalization may be smaller; use a target intrinsic if its footprint and performance are better for the specific MCU.
