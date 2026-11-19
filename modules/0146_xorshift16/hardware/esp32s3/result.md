# ESP32-S3 result: `rm_xorshift16`

## Purpose and category

Advances the fixed 16-bit xorshift-798 (7,9,8) recurrence. Category: tiny deterministic non-security diagnostic stimulus or toy simulation sequence.

## Device and build

- ESP32-S3 Xtensa LX7 at 240 MHz, COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Boot marker: `RMBOOT|candidate=146|build=20261029a`.
- Sketch footprint: 310,304 bytes flash and 30,384 bytes static RAM, including runtime, a test-only 8,192-byte orbit bitmap, and harness; not primitive-only. The primitive stores no state and uses no table.

## Tests and results

- PASS: all 65,536 state transitions matched an independent basis-column oracle.
- PASS: seed 1 visited every nonzero state exactly once, returning after period 65,535; 32,768 visited states had LSB set. Zero is fixed.
- PASS: 1,000,000 deterministic transitions checked against the independent oracle; final state `48265`.
- 10 timing batches of 100,000 calls: mean 29.14 cycles/step, range 29.14..29.15 cycles/step at 240 MHz.

## Raw serial result

```text
RMDEVICE|rm_xorshift16|PASS|exhaustive=65536|period=65535|ones=32768|longrun=1000000|longrun_final=48265|basis_oracle=1|batch=100000|mean_cycles_x100=2914|min_cycles_x100=2914|max_cycles_x100=2915|cpu_mhz=240
```

## Use and limits

Use for small reproducible, non-security stimulus when a short 16-bit sequence is sufficient. It is linear, predictable, has only 65,535 nonzero states, and zero is absorbing. Use a counter for sequencing or a reviewed PRNG/TRNG for general or security-sensitive randomness.
