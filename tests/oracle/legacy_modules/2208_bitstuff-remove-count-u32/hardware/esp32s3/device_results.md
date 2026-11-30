# ESP32-S3 device results: `rm_bitstuff_remove_count_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Tested isolated C implementation.
- Independent Python oracle materializes the supplied LSB-first bits, removes a mandatory zero after each five consecutive retained ones, rejects a nonzero or missing stuffed zero, and checks output sentinel preservation on failure.
- Each run has 5,000 cases: stuffed images of every source pattern through length 8, directed valid/malformed runs, empty and null-pointer cases, and seeded random bitstreams up to 512 bits.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 5,000 | 0 | 6.73687 µs | 9,810 |
| 2 | 5,000 | 0 | 6.54816 µs | 9,112 |
| 3 | 5,000 | 0 | 6.67131 µs | 9,241 |
| Total | 15,000 | 0 | — | — |

All cases matched the corrected independent oracle. Random inputs intentionally include malformed sequences. Maximum observed cycles are not a formal WCET guarantee.

## Footprint

The complete Arduino test harness used 278,443 bytes flash and 21,436 bytes global RAM. These are harness totals, not isolated function cost.

## Purpose and category

Category: synchronous serial framing / bit-level validation. Counts and removes the implied stuffed zero bits in a complete HDLC-like payload without producing a decoded buffer; rejects malformed runs and a missing terminal stuffed zero. Useful for receive-side accounting when decoded output is not needed.

## Limitations

Device spans were at most 512 bits, so count overflow was not exercised. The function processes a complete payload per call; it does not carry run state across chunks and does not locate flags or validate FCS. Timing depends on stream length and contents and is not WCET.
