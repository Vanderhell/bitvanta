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

ASan and UBSan: NOT RUN. Current ESP32-S3 API validation: HW NOT VERIFIED. Per-function cycles and isolated flash, static RAM, and stack measurements: NOT MEASURED.

## Scope

Results apply to the stated host toolchains and test inputs. They do not prove exhaustive correctness over every possible input. See the API reference for each function's documented input and failure behavior.
