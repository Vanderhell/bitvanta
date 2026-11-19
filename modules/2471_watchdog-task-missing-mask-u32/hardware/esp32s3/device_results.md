# ESP32-S3 device results: `rm_watchdog_task_missing_mask_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated implementation is compared with Python's fixed-width reference `required & (~alive & 0xffffffff)`.
- Each run exhausts every pair of 8-bit masks, tests 100 directed uint32 combinations (empty/all masks, bit 31 and mixed patterns), and checks 50,000 seeded full-width mask pairs.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 115,636 | 0 | 0.03673 µs | 4,288 |
| 2 | 115,636 | 0 | 0.02863 µs | 3,546 |
| 3 | 115,636 | 0 | 0.03504 µs | 3,792 |
| Total | 346,908 | 0 | — | — |

All missing-bit masks matched, including empty required masks and extra alive bits. Maximum observed cycles include interrupt/measurement variation and are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,307 bytes flash and 21,436 bytes global RAM, including runtime/USB serial support; not candidate-only cost.

## Purpose and category

Category: RTOS/watchdog task diagnostics. Returns a bitmask identifying required task heartbeats that are absent from the alive mask.

## Limitations

It does not validate heartbeat freshness, task identity, stale-bit clearing, synchronization, or watchdog policy. A direct `required & ~alive` expression can be simpler for one call site. Device coverage exhausts the 8-bit projection but samples full uint32 masks; timing is not WCET.
