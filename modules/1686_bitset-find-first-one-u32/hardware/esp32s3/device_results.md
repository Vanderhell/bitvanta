# ESP32-S3 device validation

- Primitive/category: `rm_bitset_find_first_one_u32`, 32-channel active-event selector for the least-significant set bit.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10; compile, upload and flash verification succeeded. Firmware 278,403 bytes flash and 21,436 bytes reported globals.
- Test: three deterministic runs × 34,104 words (102,312 total), zero mismatches against Python bit-scan oracle. Covered all 32 possible first-one positions with 128 randomized upper-bit patterns each, zero/all-one/directed masks, null output and sentinel preservation, and 30,000 random words per run.
- Timing: means 0.18355–0.18394 µs/call; maximum 1,313 cycles (5.47 µs) at 240 MHz. Serial transfer excluded.
- Stability: all runs completed without reset, timeout, or mismatch.
- Reproduce with `verify_device.py COM36`.
