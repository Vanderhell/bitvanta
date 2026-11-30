# ESP32-S3 validation: rm_permutation_parity_u32

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The device suite reported zero failures.

## What it does and category

Validates that an array is a permutation of `[0,length)` and returns its sign as 0 for even and 1 for odd. The category is exact integer combinatorics / permutation parity. It is stateless, uses no heap, and needs only a 32-bit validation mask plus local scalars. Length is restricted to 1..32; invalid arrays, pointers, or lengths return false without changing the output.

## Device validation

- Exhaustively tested all 46,233 permutations for lengths 1 through 8 against an independent cycle-decomposition oracle using parity `(length - cycle_count) mod 2`: PASS.
- Tested 10,000 deterministic Fisher-Yates permutations with lengths 1 through 32 against the cycle oracle: PASS.
- Checked length-32 reverse and single-swap endpoints, identity parity, zero and over-maximum lengths, null pointers, duplicate values, out-of-range values, and output preservation: PASS.
- Device suite elapsed: 302,475 microseconds for exhaustive, seeded, and invalid cases.
- Separate host GCC C11 smoke test and the candidate Python research suite passed. Candidate evidence also records strict GCC and Clang-cl source validation; MSVC and sanitizers were unavailable.

## Timing and footprint

For the reverse 32-element permutation, a 2,000-call ESP32-S3 cycle-counter sample measured 6,475 cycles per validated API call (about 27.0 microseconds at 240 MHz). An independent cycle-decomposition parity routine measured 880 cycles per call (about 3.7 microseconds), roughly 7.4 times faster on this input. The cycle routine is only an appropriate replacement for already validated permutation data; it does not perform the candidate's duplicate and range checks.

Xtensa object size for the candidate was 97 bytes of text, zero data, and zero BSS. Static stack usage from the candidate host build is 40 bytes. The full test firmware used 310,920 bytes of flash and 22,184 bytes of global RAM, leaving 305,496 bytes from the reported 327,680-byte dynamic-memory budget; these totals include the test harness. No heap allocation is performed by the candidate.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. The uploader verified written flash hashes. The isolated header copy uses C++ linkage guards for the Arduino sketch. Host strict GCC C11 smoke test passed. No target sanitizer was used; MSVC and Windows SDK/UCRT-dependent Clang-cl harness execution were unavailable in the candidate research environment.

## Embedded usefulness

Useful for validating short routing, channel, or index permutations before an orientation-sensitive transform or determinant update, when the permutation is untrusted and length is at most 32. The memory footprint is small, bounded, and deterministic.

Not useful for arrays longer than 32, already trusted data where validation is unnecessary, or latency-sensitive repeated processing: measured validation was about 7.4 times slower than the independent cycle-based parity calculation. If parity is updated along with permutation mutations, maintaining it incrementally can avoid rescanning. This primitive computes permutation sign, not parity of a bit word.

## Artifacts

`esp32s3.ino` contains the exhaustive permutation generator, cycle-count oracle, seeded length-32 testing, invalid cases, and timing samples. `verify_device.py` checks the device's case counts and zero-failure result. `tests/host_smoke.c` retains targeted even/odd and atomic-failure checks; `roundmath/` contains the C/C++-compatible experimental header copy. See `docs/result.md` for the original mathematical and research disposition.
