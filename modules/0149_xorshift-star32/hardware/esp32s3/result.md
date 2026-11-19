# ESP32-S3 device result: `rm_xorshift_star32`

## Device and build

- ESP32-S3 revision v0.2, 240 MHz, 8 MiB PSRAM present (not used); USB serial/JTAG on COM36.
- Arduino-ESP32 core 3.3.10 / Xtensa GCC 14.2.0.
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Sketch flash image: 310,792 bytes (23% of the 1,310,720-byte app partition).
- Global data: 22,192 bytes (6% of 327,680-byte SRAM); 305,488 bytes reported free.
- The sketch links an isolated copy of the candidate and the existing xorshift32 step for an in-build timing comparison. Neither is installed on the device as a persistent application; the sketch is the flashed test image.

## On-device validation

Serial result: `RMDEVICE|rm_xorshift_star32|PASS|known=4|exhaustive=65536|basis=32|random=100000|longrun=1000000|longrun_final=667C6083|checksum=688216393|star_cycles_x100=3316|star_min_x100=3315|star_max_x100=3317|plain_cycles_x100=3417|plain_min_x100=3416|plain_max_x100=3417|cpu_mhz=240`.

- Four independent known vectors; zero returns zero state and output.
- Exhaustive test of all 65,536 uint32 inputs with upper 16 bits zero.
- All 32 basis vectors.
- 100,000 deterministic full-width states compared to the direct recurrence and modular multiplication oracle.
- For every exhaustive and random output, multiplication by `0xBE736373`, the modular inverse of `0x9E3779BB` modulo `2^32`, recovered the returned next state.
- One million consecutive transitions matched the recurrence; seed 1 ended at `0x667C6083`.

## Timing and practical cost

Ten 100,000-step batches at 240 MHz measured 33.16 cycles per call for xorshift* (33.15–33.17 batch means) and 34.17 for the existing `rm_xorshift32` call in the same sketch (34.16–34.17). This tight-loop result is compiler and layout specific and does not establish that multiplication is free or that xorshift* is generally faster. It shows the configured MCU handles this fixed multiply cheaply; its output contract still adds code and does not add statistical or security guarantees. Build image footprint includes the harness and both comparison functions, not the primitive's standalone footprint.

## Embedded assessment

The specialized use case is firmware that explicitly wants an invertible multiplicative output mapping after xorshift32 and can accept this fixed multiplier. The odd multiplier means the mapping adds no collisions among nonzero next states, but preserves the low output bit and does not repair the generator's linear structure. Use plain `rm_xorshift32` when only a deterministic state progression is needed; use a reviewed PRNG or hardware entropy for stronger statistical or security requirements.

## Harness

`esp32s3.ino` calls the isolated production copy in `xorshift_star32.c`; `xorshift32.c` is linked only as the embedded comparison alternative. The direct recurrence and modular inverse checks in the sketch are test references.
