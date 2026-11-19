# ESP32-S3 validation: `rm_prbs7_step`

## Result and category

PASS on the RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Category: communications / PRBS bit-pattern generation. The routine outputs the old register MSB and advances a left-shifting, seven-bit Fibonacci LFSR for `x^7+x^6+1`.

```text
RMDEVICE|DONE|checks=1386262|states=127|invalid=6|cycles_all_seeds=16129|cycle_balance_ones=64|random_steps=100000|long_run=1270000|oracle_rows=127
```

## Coverage

- All 127 valid state transitions checked against a separately written recurrence.
- Six invalid cases: states 0, 128, 255, null state, null output, and aliased state/output; invalid calls preserve outputs/state.
- Full 127-step cycle from every one of the 127 legal seeds: each returned to its seed and emitted exactly 64 one bits.
- 100,000 deterministic seeded valid-state transitions checked for output bit and next state.
- 1,270,000 sequential calls (10,000 full periods) returned to the initial state.
- Streamed seed-1 cycle checked against Python and confirmed all 127 nonzero states appear once with 64 output ones.
- Candidate Python suite: 3 passed. Production C regression compiled with GCC C11 `-O2 -Wall -Wextra -Werror` and passed.

## Runtime and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified upload. Test firmware footprint: 310,836 bytes flash and 22,184 bytes global/static RAM, including test and serial code.

Five runs of 200,000 calls averaged 50.24 cycles/call (0.209 us at 240 MHz) through the checked API and 12.05 cycles/call (0.050 us) for the inline recurrence, a 4.17x ratio. Both loops include a volatile output-bit checksum. Timing includes the API call and input checks; it is not isolated instruction latency.

## Reproduction

Build and upload with the FQBN above, then run:

```powershell
python research/batch_0001_1000/0473_rm_prbs7_step/embedded/esp32s3/verify_device.py
```

The verifier checks each transmitted seed-1 cycle state and output bit against the independent Python recurrence.
