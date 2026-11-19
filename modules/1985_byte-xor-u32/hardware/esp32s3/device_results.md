# ESP32-S3 device results

- Board: ESP32-S3, USB-Serial/JTAG COM36, 240 MHz CPU.
- Firmware: Arduino-ESP32 3.3.10; isolated candidate source.
- Three seeded runs of 51,029 uint32 words each (153,087 total), checked against independent Python extraction/XOR of all four byte lanes.
- Coverage includes every byte value in every lane, zero, UINT32_MAX, equal-byte cancellation, known collision pair, and 50,000 random words per run.
- Result: all runs PASS; zero mismatches.
- Mean: 0.11334, 0.11267, and 0.11319 microseconds (about 27 cycles); maximum observed 1,070–1,105 cycles, affected by interrupts and not a WCET bound.
- Whole test sketch footprint: 278,359 bytes flash (21% of 1,310,720) and 21,436 bytes global RAM (6% of 327,680), including runtime/harness.
- Upload and reset succeeded. Easy collision cases were confirmed by the oracle campaign; this remains a weak diagnostic reduction, not an integrity primitive.
