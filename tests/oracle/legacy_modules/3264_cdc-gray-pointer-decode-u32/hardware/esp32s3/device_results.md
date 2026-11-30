# ESP32-S3 device validation

## Setup

ESP32-S3 dongle, chip revision v0.2, 240 MHz, USB-Serial/JTAG, Arduino-ESP32 core 3.3.10. Test firmware image: 278,383 B program storage and 21,436 B global RAM.

## Results

Three runs of 1,248,585 calls each (3,745,755 total) matched the independent prefix-XOR oracle with zero mismatches and zero Gray round-trip failures. Each run tested all 1,048,576 20-bit Gray words, nine directed words, 100,000 random full-width Gray words, and 100,000 full-width binary values encoded to Gray then decoded. For every tested Gray word, re-encoding the decoded binary value reproduced the original Gray word.

| Run seed | Calls | Value mismatches | Round-trip failures | Mean call time | Maximum call cycles |
| --- | ---: | ---: | ---: | ---: | ---: |
| 206401 | 1,248,585 | 0 | 0 | 0.106725 us | 6,132 |
| 206402 | 1,248,585 | 0 | 0 | 0.110574 us | 6,128 |
| 206403 | 1,248,585 | 0 | 0 | 0.107490 us | 5,820 |

Timing uses target cycle counts at 240 MHz; batched transport is excluded and interrupts can affect the maximum. This validates the inverse mapping only, not clock-domain synchronization or FIFO correctness.
