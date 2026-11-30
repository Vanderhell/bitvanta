# ESP32-S3 device validation

## Setup

ESP32-S3 dongle, chip revision v0.2, 240 MHz, USB-Serial/JTAG, Arduino-ESP32 core 3.3.10. Test firmware image: 278,347 B program storage and 21,436 B global RAM.

## Results

Three runs of 1,148,585 calls each (3,445,755 total) matched the independent reflected-Gray expression `binary ^ (binary >> 1)` with zero mismatches and zero adjacent-transition property failures. Each run included every value in 0..2^20-1, nine directed values including `UINT32_MAX -> 0`, and 100,000 seeded full-width uint32 values. For adjacent modular binary values in the sequence, the Gray outputs differed by exactly one bit.

| Run seed | Calls | Value mismatches | Adjacent-property failures | Mean call time | Maximum call cycles |
| --- | ---: | ---: | ---: | ---: | ---: |
| 206385 | 1,148,585 | 0 | 0 | 0.015071 us | 6,079 |
| 206386 | 1,148,585 | 0 | 0 | 0.015504 us | 4,283 |
| 206387 | 1,148,585 | 0 | 0 | 0.015500 us | 4,286 |

Target cycle measurements are at 240 MHz; batched serial transport is excluded. The maximum can include asynchronous device interrupts. This validates the integer mapping only and does not validate clock-domain synchronization, timing/skew constraints, or metastability behavior.
