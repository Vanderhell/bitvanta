# ESP32-S3 device validation

- Primitive/category: `rm_bitset_find_first_zero_u32`, 32-slot resource bitmap selector for finding the first free slot.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10; compile, upload and flash verification succeeded. Firmware 278,403 bytes flash, 21,436 bytes reported globals.
- Test: three deterministic runs × 34,103 words (102,309 total), zero mismatches against a Python bit-scan oracle. Each run included all 32 possible first-zero positions with 128 randomized upper-bit patterns per position, plus all-one/no-free case, directed masks, null output and sentinel preservation, and 30,000 random words.
- Timing: mean 0.17607–0.17694 µs/call; maximum 1,318 cycles (5.49 µs) at 240 MHz. Serial transfer excluded.
- Stability: all runs completed without reset, timeout, or mismatch.
- Reproduce with `verify_device.py COM36`.
