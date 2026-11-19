# ESP32-S3 device result: `rm_mask_first_run_u32`

## Outcome

PASS on the ESP32-S3 at 240 MHz. Category: bit manipulation / bitmap field extraction.

## What it does

For a nonzero mask, finds the least-significant run of one bits and returns its start position and width. It rejects zero, null outputs, and aliased output pointers without modifying either output. Useful for parsing the first active field in packet flags, register masks, or sparse bitmaps.

It does not enumerate later runs. The bounded scan can be slower than target `ctz`/count-trailing-ones intrinsics and varies with input pattern; maintain metadata instead when masks are repeatedly scanned.

## Device and build

- Board: ESP32-S3, USB-Serial/JTAG, 240 MHz
- Arduino ESP32 core: 3.3.10
- Compiler: Xtensa GCC 14.2.0
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`
- Sketch footprint: 310,284 bytes flash and 22,192 bytes global RAM, including runtime and harness.

## Verification

- Independent bit-scan oracle locates the first set bit and counts its following one-run.
- Exhaustive: all 65,536 low-16-bit masks; zero checked as invalid.
- One million seeded full-width masks, seed `0x524D0087`.
- Checked run at bit 31, full-width run, multiple separated runs, null/aliased outputs, and unchanged outputs on failure.
- All checks passed. Checksum: `3001606`.

## Target timing

25 batches of 10,000 calls at 240 MHz using mask `0x0000F000` (12 low zeroes, first run at bit 12, width 4):

- Mean: 19,902 cycles per 100 calls = 199.02 cycles/call
- Minimum: 19,898 cycles per 100 calls = 198.98 cycles/call
- Maximum: 19,909 cycles per 100 calls = 199.09 cycles/call
- One-million-case differential run: 185,975,826 cycles including oracle work.

Cycle cost depends on the mask; this one has a 12-bit leading scan. The full sketch footprint includes tests and runtime rather than production-only linked size.

## Raw device output

```text
RMDEVICE|rm_mask_first_run_u32|PASS|stress=1000000|exhaustive=65536|checksum=3001606|stress_cycles=185975826|batch=10000|min_cycles_x100=19898|mean_cycles_x100=19902|max_cycles_x100=19909|cpu_mhz=240
```
