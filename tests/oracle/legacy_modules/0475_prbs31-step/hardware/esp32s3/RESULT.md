# ESP32-S3 validation: `rm_prbs31_step`

## Result and category

PASS on the RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Category: communications / PRBS bit-pattern generation. The function outputs the old state MSB and advances a 31-bit left-shifting Fibonacci register using taps 30 and 27.

```text
RMDEVICE|DONE|checks=1100044|edge_states=39|invalid=5|random=100000|long_run=1000000|oracle_rows=1024
```

## Coverage

- 39 boundary, alternating-bit and one-hot valid states checked for old-MSB output and next state.
- Five invalid conditions: states 0, `0x80000000`, `UINT32_MAX`, null state and null output; invalid calls preserve writable objects.
- 100,000 deterministic valid full-width states checked on-device against the separately written tap recurrence.
- One million sequential transitions compared step by step against the independent recurrence.
- A streamed sequence prefix of 1,024 bits from seed 1 matched Python exactly and visited 1,024 distinct states.
- The complete period is not enumerated on device. The experiment's GF(2) polynomial-order proof establishes the `2^31-1` period.
- Candidate Python suite: 3 passed. Production C regression compiled with strict GCC C11 flags and passed.

## Runtime and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified upload. Validation firmware used 310,804 bytes flash and 22,184 bytes global/static RAM.

Five runs of 200,000 calls averaged 48.24 cycles/call (0.201 us at 240 MHz) through the checked API and 34.17 cycles/call (0.142 us) for the inline recurrence, a 1.41x ratio. Both loops include a volatile output-bit checksum; the API timing includes call and validation overhead.

## Reproduction

Build and upload with the FQBN above, then run:

```powershell
python research/batch_0001_1000/0475_rm_prbs31_step/embedded/esp32s3/verify_device.py
```

The verifier checks the 1,024 streamed state/output rows against Python's exact integer recurrence.
