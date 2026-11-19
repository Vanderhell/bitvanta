# ESP32-S3 device results

- Board: ESP32-S3 on USB-Serial/JTAG COM36, CPU fixed at 240 MHz.
- Firmware: Arduino-ESP32 3.3.10; isolated candidate implementation.
- Three deterministic runs of 51,028 words each (153,084 total), checked against Python's exact sum of four extracted octets.
- Each run includes every byte value 0–255 at each of four byte positions, zero, UINT32_MAX, representative words, and 50,000 random uint32 words.
- Result: all runs PASS, zero mismatches.
- Mean execution: 0.14249, 0.14219, and 0.14227 microseconds (about 34 cycles); max observed 1,114 cycles in each run, likely periodic interrupt activity; not a WCET bound.
- Whole test sketch footprint: 278,327 bytes flash (21% of 1,310,720), 21,436 bytes global RAM (6% of 327,680); includes runtime and serial harness.
- Firmware upload and target reset succeeded. Target accuracy does not change the weak-checksum collision limitation.
