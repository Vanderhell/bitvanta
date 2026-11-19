# ESP32-S3 device results

- Board: ESP32-S3, USB-Serial/JTAG COM36, fixed 240 MHz.
- Firmware: Arduino-ESP32 3.3.10; isolated candidate implementation.
- Three seeded runs of 50,132 words each (150,396 total), independently checked against Python nibble extraction and summation.
- Per run includes all 128 one-nibble-position/value combinations, zero, UINT32_MAX, representative ordered words, and 50,000 random uint32 values.
- Result: all runs PASS; zero mismatches.
- Mean execution: 0.23880, 0.23831, and 0.23911 microseconds (about 57 cycles); max observed 1,137 cycles in each run, likely including periodic interrupts; not a WCET claim.
- Whole test sketch footprint: 278,359 bytes program storage (21% of 1,310,720), 21,436 bytes global RAM (6% of 327,680). This includes runtime and the serial harness.
- Firmware upload and device reset succeeded. The result supports the arithmetic implementation; it does not strengthen the primitive's intentionally narrow checksum/fingerprint use case.
