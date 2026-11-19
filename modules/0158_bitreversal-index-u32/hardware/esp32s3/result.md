# ESP32-S3 device result: `rm_bitreversal_index_u32`

## Device and build

- ESP32-S3 revision v0.2, 240 MHz, 8 MiB PSRAM present (not used); USB serial/JTAG on COM36.
- Arduino-ESP32 core 3.3.10 / Xtensa GCC 14.2.0.
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Sketch flash image: 310,888 bytes (23% of the 1,310,720-byte app partition).
- Global data: 22,192 bytes (6% of 327,680-byte SRAM); 305,488 bytes reported free.
- The reference reverses bits with independent fixed swap masks (1-, 2-, 4-, 8-, and 16-bit groups); it does not copy the implementation loop.

## On-device validation

Serial result: `RMDEVICE|rm_bitreversal_index_u32|PASS|known=6|exhaustive=131071|per_width=100000|differential=1600000|invalid=34|api_cycles_x100=20703|api_min_x100=20703|api_max_x100=20705|loop_cycles_x100=10747|loop_min_x100=10747|loop_max_x100=10748|cpu_mhz=240`.

- Six fixed cases include width zero, width one, 4-bit vectors, width 32, and the high bit.
- Exhaustive valid inputs for every width 0-16: 131,071 cases, checked against the masked-swap oracle and reversal involution.
- For each width 17-32, 100,000 seeded valid indices were checked against the oracle and reversed back (1,600,000 cases).
- 34 invalid conditions covered out-of-range indices at widths 0-31, width 33, and null output pointer. Every rejected call preserved its sentinel.
- Width-32 behavior was exercised without a shift by 32.

## Timing and practical cost

Ten batches of 100,000 width-16 values on the 240 MHz target measured **207.03 cycles per checked API call** (207.03-207.05) versus **107.47 cycles** (107.47-107.48) for a direct 16-step loop. The comparison checksums matched. This includes the checked API's pointer/width/range contract; it is about 1.93x the loop cost in this setup. For a hot FFT inner loop, validate indices outside the loop or use a target bit-reversal instruction/table when appropriate.

## Embedded assessment

Useful when the width is dynamic or untrusted and a reusable API must reject out-of-range indices without modifying output. It is a narrow DSP/FFT address helper. When width and range are already proven, an inline loop, byte-reversal composition, hardware instruction, or precomputed table may be faster. It has no floating-point dependency or persistent memory.

## Harness

`esp32s3.ino` links the isolated C implementation in `bitreversal_index_u32.c`. The independent swap-mask oracle and benchmark loop are test-only.
