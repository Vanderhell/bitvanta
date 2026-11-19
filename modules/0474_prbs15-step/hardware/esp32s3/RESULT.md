# ESP32-S3 validation: `rm_prbs15_step`

## Result and category

PASS on the RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Category: communications / PRBS bit-pattern generation. The function outputs the old state MSB and advances the 15-bit left-shifting Fibonacci LFSR for `x^15+x^14+1`.

```text
RMDEVICE|DONE|checks=1377918|states=32767|invalid=5|full_cycle=32767|cycle_balance_ones=16384|five_seed_cycles=163835|random=100000|long_run=1048544|oracle_rows=512
```

## Coverage

- All 32,767 legal state transitions independently checked against the tap recurrence.
- Five invalid cases: states 0, `0x8000`, `0xffff`, null state, and null output; no mutation on failure.
- A full 32,767-step cycle from seed 1 tracked with a visited-state bitset, returning to seed 1 after visiting every valid state exactly once and producing 16,384 ones.
- Five further full cycles from distinct seeds (163,835 steps total), each returning to its seed.
- 100,000 deterministic seeded valid states checked for output bit and next state.
- 1,048,544 sequential calls (32 full periods) returned to the initial state.
- A 512-step streamed cycle prefix matched the independent Python recurrence and contained no repeated states.
- Candidate Python suite: 3 passed. Production C regression compiled with strict GCC C11 flags and passed.

## Runtime and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified upload. Validation firmware used 310,984 bytes flash and 26,280 bytes global/static RAM, including a 4 KiB visited-state bitset.

Five runs of 200,000 calls averaged 51.25 cycles/call (0.214 us at 240 MHz) via API and 13.06 cycles/call (0.054 us) inline, a 3.92x ratio. Both loops include a volatile output-bit checksum; timing includes API call and validation overhead.

## Reproduction

Build and upload with the FQBN above, then run:

```powershell
python research/batch_0001_1000/0474_rm_prbs15_step/embedded/esp32s3/verify_device.py
```

The verifier checks each of 512 streamed transitions from seed 1 against Python. The on-device cycle walk tests the complete period.
