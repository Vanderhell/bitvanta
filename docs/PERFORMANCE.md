# Performance

## ESP32-S3 validation run (2026-12-08)

All 28 enabled Bitvanta direct test programs passed on ESP32-S3 rev v0.2 at 240 MHz. The image was built using ESP-IDF 5.5.1, Xtensa GCC 14.2.0, and `-O3`.

This test firmware contains no API cycle benchmarks. Per-API cycles, isolated library flash, static RAM contribution, and stack maxima are **not measured**. The complete validation firmware image was 204,320 bytes, including ESP-IDF runtime and test harness.
