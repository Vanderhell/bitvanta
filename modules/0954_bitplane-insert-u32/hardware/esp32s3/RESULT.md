# ESP32-S3 result: `rm_bitplane_insert_u32`

## Disposition and category

**SPECIALIZED; isolated.** Category: in-place fixed-block bit-plane replacement for exactly 32 uint32 words.

## Board and differential evidence

- Board: RoundMath ESP32-S3 Dongle v0.2, ESP32-S3 LX7 at 240 MHz; Arduino ESP32 core 3.3.10. Firmware was flashed to COM36 and flash hash verified.
- 2,152 device block updates matched an independent Python word-wise replacement model. The set covered all 1,024 plane/index one-hot masks, 128 directed plane/mask combinations, and 1,000 seeded full-width blocks.
- Every updated block was checked by extracting the selected plane with `rm_bitplane_extract_u32`; it recovered the requested mask. The Python oracle also compared every word to ensure all unselected bits remained unchanged.
- Startup tests rejected null input and plane 32; invalid plane left the word array unchanged. No valid-call mismatch.
- Existing strict GCC host test passed. Python differential passed 320,000 randomized inserts across all planes, checking extraction inverse and preservation of other bits. Strict Xtensa GCC `-Wconversion -Werror`, Clang, and clang-cl source compiles passed. ASan/UBSan runtimes unavailable in MinGW.
- Stateless block mutation; long-run accumulated-state testing does not apply.

## Measured cost

- Target timing: 323 cycles per 32-word plane insert, about 1.35 microseconds at 240 MHz. Includes loop and volatile harness overhead.
- Xtensa GCC 14.2.0 at `-Os`: 60 B `.text`, zero `.data`/`.bss`, 32 B reported static stack.
- Complete Arduino comparison firmware: 310,168 B flash, 22,184 B globals; startup free heap 352,636 B. Includes Arduino runtime and serial harness.
- Host GCC `-O2`, one million inserts: API and inline reference each took 0.027 s and produced the same sink, 1,731,943,164.

## Embedded usefulness

**Useful when:** fixed 32-lane communications, storage, or DSP code receives a 32-bit mask and needs to update that plane in a block while preserving every other sample bit.

**Not useful when:** block size is variable, only one word needs a bit update, or packing a full block is unnecessary. A local single-word mask operation is simpler for isolated updates; floating point is irrelevant.

## Redundancy analysis and rationale

This is complementary to candidate #953, which extracts a plane; together they provide a precise insert/extract round trip. No production API provides this exact in-place 32-word plane update. Keep SPECIALIZED and isolated because the fixed block makes the bit order and preservation contract reusable, while partial blocks and stream serialization are outside scope.
