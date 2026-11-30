# ESP32-S3 validation: `rm_distance_hamming_bytes_u32`

## Result

PASS on the RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Device marker:

```text
RMDEVICE|DONE|checks=172921|byte_pairs=65536|short_sequences=7381|invalid_pointer_cases=4|random_arrays=100000|oracle_rows=512
```

All 512 full-byte-array records streamed from the device matched the independent Python oracle.

## Coverage

- All 65,536 possible ordered pairs of one-byte values.
- All 7,381 ordered equal-length sequence pairs for lengths 0..4 over `{0,1,255}`.
- Four pointer-contract cases: null inputs at zero length, null input with positive length preserving output, null output rejection, and the second null-input ordering.
- 100,000 deterministic random arrays, lengths 0..256, generated and checked on-device against a direct mismatch counter.
- 512 further deterministic arrays (lengths 0..256), both byte sequences streamed as hex and independently checked by Python `oracle/model.py`.
- Five timing runs of 100,000 calls over fixed prefilled 64-byte arrays, with volatile checksum.
- Strict GCC C11 `-O2 -Wall -Wextra -Werror` test harness passed. GCC DLL / Python ctypes differential passed 65,536 single-byte pairs, 100,000 seeded arrays of lengths 0..256 and transactional null-input behavior.

## Build and measurement

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. The isolated implementation source/header were copied directly into this sketch and uploaded to COM36; esptool verified the image. Arduino reported 310,672 bytes flash and 23,856 bytes global/static RAM, including the harness's input and hex-output buffers.

Measured `cycles/call avg=753.91 min=753.88 max=754.03` (about 3.141 us average at 240 MHz). Inputs are prefilled and are not generated in the timing loop. The loop includes API/output handling and checksum work. Stack watermark was not measured.

## Reproduction

Compile the sketch with the FQBN above, upload to COM36, then run:

```powershell
python research/batch_1001_2000/1931_rm_distance_hamming_bytes_u32/embedded/esp32s3/verify_device.py
```

The verifier resets the board, checks each `HMB` hex-array row against the Python oracle, requires 512 rows and the firmware `DONE` marker, then prints timing and device coverage. Seed: `0x1931C0DE`.
