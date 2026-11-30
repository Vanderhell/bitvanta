# ESP32-S3 device validation: rm_bit_insert_u64

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Production firmware: 278,675 bytes flash image, 21,436 bytes static RAM.

Independent Python integer oracle inserts a right-aligned field into inclusive range `[first,last]`. All 2,080 ranges per boundary value were tested with maximal valid fields and oversized fields when representable; malformed bounds and null output were checked for false return and unchanged sentinel. Each run added 100,000 seeded arbitrary values, fields and bounds, including null-pointer probes.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 124,990 | 0 | 55.53 | 4,444 |
| 2 | 124,990 | 0 | 55.55 | 3,733 |
| 3 | 124,990 | 0 | 55.37 | 4,732 |

All 374,970 calls matched, including atomic rejection. Mean latency about 0.231 us at 240 MHz. Observed maxima are not WCET bounds. Stateless routine exercised over full serial batches.
