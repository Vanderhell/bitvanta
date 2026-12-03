# Testing

## Run the test suite

```sh
cmake -S . -B build -DBITVANTA_BUILD_TESTS=ON -DBITVANTA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory with CMAKE_BUILD_TYPE=Release for optimized builds. The test configuration keeps checks active in Release.

## Recorded results

GCC 16.1.0, Clang 22.1.7 (Windows GNU target), and MSVC 19.42.34444 each passed 87/87 CTest entries in Debug and Release with strict warnings. All 30 public headers compile independently as C99 and together as C++98. The test suite contains direct calls for all 30 public functions; direct-call coverage does not itself prove complete semantic coverage.

Bitplane extraction and insertion tests check all 32 plane positions and run 100,000 deterministic 32-word blocks apiece. Their independent references verify selected-bit mapping and preservation of every nonselected bit; invalid plane and pointer cases use explicit checks that stay active in Release.

Block bitwidth checks every single-bit boundary, zero and `UINT32_MAX`, then runs 100,000 deterministic blocks against an independent interval definition: a nonzero maximum has width `w` when `2^(w-1) <= max < 2^w`. Failure cases preserve the prior output.

Nibble sum, byte sum, and byte XOR tests remain active in Release and compare 100,000 seeded 32-bit words each with per-digit reference loops, in addition to every digit position and maximum-value checks. Byte Hamming distance tests remain active in Release and cover all byte pairs, all sequences of lengths 0–4 over a three-value alphabet, and 100,000 seeded pairs of buffers up to 64 bytes; the independent reference counts unequal bytes and checks symmetry and output preservation.

PRBS7, PRBS15, and PRBS31 tests no longer rely on `assert`; each executes one million steps while checking every emitted bit and state against a test-local LFSR recurrence, verifies the documented cycle return for PRBS7/15 and the expected million-step state for PRBS31, and checks invalid zero/out-of-width states and null pointers.

Compare-swap now retains its 65,536 ordered byte-pair cases and 200,000 seeded full-width pairs with active Release checks. Bit-reversal index retains exhaustive round trips for widths 0–16 and explicit width-32, invalid-width, range, and output-preservation boundaries with active checks.

After these test updates, the current GCC 16.1.0 strict standard configuration (`BITVANTA_BUILD_ARCHIVED_MODULE_TESTS=OFF`) passed **59/59 CTest** entries in Debug and Release. The previously recorded GCC/Clang/MSVC 87-test matrix belongs to an earlier configuration and has not been rerun for this update.

Package consumption: installed the library to a temporary prefix and built and ran a separate strict C99 consumer using `find_package(Bitvanta CONFIG REQUIRED)` and `Bitvanta::Bitvanta` with GCC 16.1.0. Result: PASS. This verifies the installed CMake package on this toolchain, not every platform or library package.

ASan and UBSan: NOT RUN. Current ESP32-S3 API validation: HW NOT VERIFIED. Per-function cycles and isolated flash, static RAM, and stack measurements: NOT MEASURED.

## Scope

Results apply to the stated host toolchains and test inputs. They do not prove exhaustive correctness over every possible input. See the API reference for each function's documented input and failure behavior.
