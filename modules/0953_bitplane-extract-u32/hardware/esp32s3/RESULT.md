# ESP32-S3 result: `rm_bitplane_extract_u32`

## Disposition and category

**SPECIALIZED; isolated.** Category: fixed-block bit-matrix transform that extracts one selected bit plane from exactly 32 uint32 words.

## Board and differential evidence

- Board: RoundMath ESP32-S3 Dongle v0.2, ESP32-S3 LX7 at 240 MHz; Arduino ESP32 core 3.3.10. Firmware was flashed to COM36 and flash hash verified.
- 2,028 device blocks produced 64,896 outputs matching an independent Python bit-index oracle. The set included every one-hot word-index/plane pair (1,024 blocks), all-zero/all-one/alternating/deterministic-pattern blocks, and 1,000 seeded full-width blocks tested at all 32 planes.
- Null input, null output, and plane 32 were rejected at startup; the output sentinel remained unchanged. No valid-plane mismatch.
- Existing strict GCC test and Python ctypes differential passed (10,000 blocks x 32 planes = 320,000 outputs). Strict Xtensa GCC `-Wconversion -Werror`, Clang, and clang-cl source compiles passed. ASan/UBSan runtimes are unavailable in MinGW.
- Stateless block transform; long-run accumulated-state testing does not apply.

## Measured cost

- Device timing: 362 cycles per extracted plane, about 1.51 microseconds at 240 MHz. Includes loop and volatile plane/output handling.
- Xtensa GCC 14.2.0 at `-Os`: 76 B `.text`, zero `.data`/`.bss`, 32 B reported static stack.
- Complete Arduino test image: 309,956 B flash, 22,184 B globals; startup free heap 352,636 B. Whole-image values include Arduino runtime and serial harness.
- Host GCC `-O2`, one million planes from the same fixed block: helper 0.042 s; inline bit loop 0.041 s. No MCU inference from host timing.

## Embedded usefulness

**Useful when:** packet or storage code has 32 aligned words and needs to gather one flag/bit across all lanes for bit-sliced coding, SIMD staging, or fixed-width telemetry packing. The bit order is explicit and the output is a compact 32-bit mask.

**Not useful when:** the block size differs from 32, only one input bit is needed, or inputs must first be gathered into a fixed 128-byte block. A caller's local loop can be clearer for one-off use; floating point is irrelevant. This function does not pack a stream or handle partial blocks.

## Redundancy analysis and rationale

No exact 32-word bit-plane extraction API was found in production. Existing bit-gather/interleave helpers implement smaller fixed mappings and do not expose this block contract. Keep SPECIALIZED and isolated: it is a precise reusable transform for fixed 32-lane data, with a bounded 32-iteration loop and small target footprint.
