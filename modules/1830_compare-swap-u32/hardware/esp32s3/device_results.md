# ESP32-S3 device validation ? rm_compare_swap_u32

- ESP32-S3 QFN56 rev v0.2, Arduino core 3.3.10, 240 MHz, COM36. Firmware build/upload and flash hash verification passed.
- Sketch footprint: 278,419 B flash (21%), 21,436 B global RAM (6%), including runtime/harness.
- Three runs ? 30,025 pairs (90,075 total): all 25 combinations of `{0,1,0x7fffffff,0x80000000,UINT32_MAX}` plus 30,000 seeded full-width pairs each.
- Independent Python unsigned integer sort oracle; output must equal `(min(a,b),max(a,b))` in uint32 order.

| Run | Pairs | Mismatches | Mean time/call | Max cycles |
|---:|---:|---:|---:|---:|
| 1 | 30,025 | 0 | 0.01876 us | 71 |
| 2 | 30,025 | 0 | 0.01889 us | 1,046 |
| 3 | 30,025 | 0 | 0.01877 us | 5 |

All 90,075 pairs matched, including high-bit ordering (`0x80000000` is greater than `0x7fffffff` unsigned). Rare max-cycle readings are interrupt/preemption outliers; typical operation is only a few cycles. Useful as a named compare-exchange step in unsigned sorting networks or interval normalization. Signed `rm_sort2_i32` has a distinct ordering contract and is not interchangeable for high-bit words; a local `if` remains equivalent at a single call site. SPECIALIZED remains supported. Stateless; no long-run test applies.
