# ESP32-S3 device result: `rm_permute_xor_rotate_u32`

## Device and build

- ESP32-S3 revision v0.2, 240 MHz, 8 MiB PSRAM present (not used); USB serial/JTAG on COM36.
- Arduino-ESP32 core 3.3.10 / Xtensa GCC 14.2.0.
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Sketch flash image: 310,668 bytes (23% of the 1,310,720-byte app partition).
- Global data: 22,192 bytes (6% of 327,680-byte SRAM); 305,488 bytes reported free.
- The test-only Gaussian elimination uses a 32-row 64-bit augmented matrix on the stack; production primitive uses no tables or dynamic memory.

## On-device validation

Serial result: `RMDEVICE|rm_permute_xor_rotate_u32|PASS|raw_rotation_pairs=65536|effective_pairs=1024|basis=32768|inverse_cases=102400|random=100000|checksum=1133844653|batch=100000|mean_cycles_x100=3015|min_cycles_x100=3014|max_cycles_x100=3015|cpu_mhz=240`.

- All 65,536 pairs of raw uint8 rotation amounts were checked against an independent 64-bit rotate oracle; rotations are reduced modulo 32.
- For all 1,024 effective rotation pairs `(0..31, 0..31)`, all 32 basis vectors were checked and a Gaussian-elimination inverse matrix was built on-device.
- 100 random full-width values for each effective pair (102,400 total) matched the oracle and round-tripped through the inverse matrix.
- 100,000 additional deterministic random full-width values and uint8 rotation pairs matched.
- Degenerate parameters such as zero and equal rotations are included in the exhaustive pair sweep.

## Timing and practical cost

Ten batches of 100,000 calls at fixed rotations 7 and 19 measured **30.15 cycles per word** at 240 MHz (30.14–30.15 batch means), roughly 126 ns per word in this tight loop. This is a target/build-specific result. No persistent state, tables, or allocations are needed.

## Embedded assessment

Useful when firmware needs a reversible, table-free linear bit transform inside a larger permutation or deterministic data ordering. It is not cryptographic and does not provide nonlinear diffusion; a bit rotation or fixed local expression may be simpler for one configuration, while a reviewed nonlinear construction is needed for security-sensitive use.

## Harness

`esp32s3.ino` links the isolated implementation in `permute_xor_rotate_u32.c`. The rotate oracle uses uint64 intermediates, and the inverse check uses independently assembled GF(2) Gaussian elimination.
