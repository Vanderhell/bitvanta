# ESP32-S3 device result: `rm_mask_longest_run_u32`

## Outcome

PASS on the ESP32-S3 at 240 MHz. Category: bit manipulation / longest-run selection.

## What it does

For a nonzero 32-bit mask, returns the start and width of its longest contiguous run of ones. Equal-length runs select the lowest bit position. This can choose the widest available field in a bitmap or priority map. It is unnecessary when only a boolean, run count, or first run is needed; target bit-scan intrinsics or maintained metadata may be faster.

## Device and build

- Board: ESP32-S3, USB-Serial/JTAG, 240 MHz
- Arduino ESP32 core: 3.3.10
- Compiler: Xtensa GCC 14.2.0
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`
- Sketch footprint: 310,336 bytes flash and 22,192 bytes global RAM, including runtime and harness.

## Verification

- Independent oracle enumerates one-runs by bit position and applies the longest-width / lowest-start tie rule.
- Exhaustive: all 65,536 low-16-bit masks.
- One million seeded full-width masks, seed `0x524D0088`.
- Directed cases: zero, full word, alternating bits, separated runs, and high-bit runs.
- Checked null/aliased outputs and unchanged values on failure.
- All checks passed. Checksum: `16055376`.

## Target timing

25 batches of 10,000 calls at 240 MHz on alternating mask `0x55555555` (16 one-bit runs; lowest start wins):

- Mean: 42,617 cycles per 100 calls = 426.17 cycles/call
- Minimum: 42,609 cycles per 100 calls = 426.09 cycles/call
- Maximum: 42,623 cycles per 100 calls = 426.23 cycles/call
- One-million-case differential run: 1,194,632,625 cycles including independent oracle enumeration.

This adversarial pattern forces the scan across most of the word and illustrates the data-dependent cost. Complete sketch footprint includes runtime and tests, not production-only linked size.

## Raw device output

```text
RMDEVICE|rm_mask_longest_run_u32|PASS|stress=1000000|exhaustive=65536|checksum=16055376|stress_cycles=1194632625|batch=10000|min_cycles_x100=42609|mean_cycles_x100=42617|max_cycles_x100=42623|cpu_mhz=240
```
