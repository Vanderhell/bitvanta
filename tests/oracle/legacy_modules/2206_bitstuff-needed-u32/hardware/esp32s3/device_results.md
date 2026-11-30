# ESP32-S3 device results: `rm_bitstuff_needed_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, 240 MHz; USB Serial/JTAG on COM36.
- Tested isolated C implementation.
- Independent Python oracle uses arbitrary-precision integer division `input_bits // 5`; it checks null-output failure and sentinel preservation.
- Each run contains lengths 0..100,000, values around multiples of five, byte boundaries, UINT32 endpoints, and 20,000 seeded uint32 lengths with periodic null-output cases.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 120,016 | 0 | 0.05842 µs | 1,057 |
| 2 | 120,016 | 0 | 0.05859 µs | 1,057 |
| 3 | 120,016 | 0 | 0.05862 µs | 1,057 |
| Total | 360,048 | 0 | — | — |

All cases matched, including UINT32_MAX / 5. Maximum observed cycles are not a formal WCET guarantee.

## Footprint

The complete Arduino serial harness compiled to 278,355 bytes flash and 21,436 bytes global RAM. This is not isolated primitive size.

## Purpose and category

Category: synchronous serial framing / bit-stuff buffer sizing. Returns the tight worst-case count of inserted bits for a fresh frame under insert-zero-after-five-ones: floor(input bits / 5). Useful for reserving bounded output capacity without scanning payload contents.

## Limitations

The bound assumes a fresh stuffer state and excludes flags or other fields unless included in the supplied bit count. It returns extra bits only, not total output capacity. Device testing covered arithmetic boundaries and seeded uint32 values; this formula needs no payload materialization. Timing does not establish WCET.
