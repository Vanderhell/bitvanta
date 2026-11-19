# ESP32-S3 device result: `rm_xorshift64`

## Device and build

- ESP32-S3 revision v0.2, 240 MHz, 8 MiB PSRAM present (not used); USB serial/JTAG on COM36.
- Arduino-ESP32 core 3.3.10 / Xtensa GCC 14.2.0.
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified image hash.
- Sketch flash image: 311,528 bytes (23% of the 1,310,720-byte app partition).
- Global data: 22,192 bytes (6% of 327,680-byte SRAM); 305,488 bytes reported free.
- The benchmarked production step is a small C implementation. Test-only matrix powering uses a 512-byte column matrix plus scratch matrix on stack; this is not required by the primitive.

## On-device validation

Serial result: `RMDEVICE|rm_xorshift64|PASS|known=4|basis=64|random=100000|composition=10000|longrun=1000000|longrun_final=A2261388B6F4C14E|period_vectors=8|period=18446744073709551615|checksum=15054722679651234239|batch=100000|mean_cycles_x100=2713|min_cycles_x100=2713|max_cycles_x100=2714|cpu_mhz=240`.

- Four fixed vectors, including zero, one, mixed pattern, and `UINT64_MAX`.
- All 64 basis vectors.
- 100,000 deterministic pseudorandom uint64 transitions compared to the independent direct recurrence.
- 10,000 composition checks with segment lengths below 256.
- One million consecutive transitions checked against the recurrence; seed 1 ended at `0xA2261388B6F4C14E`.
- Independent GF(2) matrix powers checked `T^(2^64-1)(1)=1` and `T^((2^64-1)/q)(1) != 1` for every prime q in `{3,5,17,257,641,65537,6700417}`. This proves the full nonzero orbit for this recurrence and seed without billions of MCU iterations; it is not an enumeration of all 64-bit states.

## Timing and practical cost

Ten batches of 100,000 transitions measured **27.13 cycles per call on average** (batch means 27.13–27.14) at 240 MHz, roughly 113 ns per call in this tight loop. The measurement includes the loop and state dependency and is target/build dependent. SRAM cost for the actual primitive is caller-owned 8-byte state and no tables; the matrix test workspace is test-only.

## Embedded assessment

On this 32-bit ESP32-S3, the 64-bit step is fast enough for deterministic diagnostic sequences and test variation, but xorshift32 is a smaller-state alternative when its period is sufficient. The larger period is not a security property: xorshift remains linear and predictable, and zero is absorbing. Use `SPECIALIZED` status for firmware that specifically benefits from a 64-bit recurrence/state; do not use it for keys, tokens, or security-sensitive randomness.

## Harness

`esp32s3.ino` calls the isolated copy of the production C implementation in `xorshift64.c`. Recurrence and matrix routines are independent test oracles only.
