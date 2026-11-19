# ESP32-S3 device results: `rm_bitstuff_count_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Tested isolated C implementation.
- Independent Python oracle follows the input LSB-first bit sequence and counts inserted zeros after each run of five ones; it checks pointer errors and unchanged output sentinel.
- Each run contains 5,000 cases: every bit pattern through length 8, directed five-one thresholds and cross-byte sequences, all-zero/all-one and partial-byte cases, invalid pointers, and seeded random spans up to 512 bits.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 5,000 | 0 | 12.05374 µs | 7,467 |
| 2 | 5,000 | 0 | 12.01557 µs | 7,513 |
| 3 | 5,000 | 0 | 11.98539 µs | 7,483 |
| Total | 15,000 | 0 | — | — |

The three runs matched. The largest observed cycle count is not a formal WCET guarantee.

## Footprint

Complete Arduino test harness: 278,431 bytes flash and 21,436 bytes global RAM. These are harness totals, not isolated primitive size.

## Purpose and category

Category: synchronous serial framing / bit-level processing. Counts inserted zero bits for HDLC-style bit stuffing, scanning the declared LSB-first input bit span. Useful for frame-cost accounting, diagnostics, or a pre-encoding pass when exact inserted-bit count is needed.

## Limitations

The device test covers spans through 512 bits, not extreme count-overflow lengths. A separate call starts with no run state, so callers cannot split a frame across chunks with this stateless API. Test timings depend on span length and bit pattern and do not establish WCET.
