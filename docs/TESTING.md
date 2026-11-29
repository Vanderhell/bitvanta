# Testing

## Reproduce

```sh
cmake -S . -B build-debug -DBITVANTA_BUILD_TESTS=ON -DBITVANTA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug --config Debug
ctest --test-dir build-debug -C Debug --output-on-failure
cmake -S . -B build-release -DBITVANTA_BUILD_TESTS=ON -DBITVANTA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --config Release
ctest --test-dir build-release -C Release --output-on-failure
```

## Current source revision results

- GCC 16.1.0 strict C99 Debug: 86/86 CTest entries PASS.
- GCC 16.1.0 strict C99 Release: 86/86 CTest entries PASS.
- Thirty namespaced public headers compile individually as C99; the combined
  set compiles as C++98.
- The maintained test-source inventory directly references all 30 public
  functions. This is syntactic coverage, not complete contract or oracle
  coverage.
- Preserved module test snapshots are included in the 86 CTest entries.
- Clang, MSVC, ASan, UBSan and current installed-package consumer: NOT RUN. Exact
  pre-documentation commit `69573b595d23ba2ae82e59f124fa6716af5342bd` Actions run
  [46312444981](https://github.com/Vanderhell/bitvanta/actions/runs/46312444981):
  9/9 jobs failed before steps because of GitHub account billing/spending limit;
  remote tests did not execute.

Checks remain active in Release; CMake undefines `NDEBUG` for test targets.
The pre-release `pc_*` and `compare_swap_u32.h` alias-only headers and the
compatibility smoke test were removed. The supported API is the 30 namespaced
functions under `include/bitvanta/`.

## Hardware

Current namespaced revision: **HW NOT VERIFIED**. No per-function hardware
result or cycle measurement is recorded. Prior project-level hardware evidence
does not identify all current public API calls and is not treated as current
revision validation.

## Scope limitations

The direct-call inventory is not code coverage, a proof of correctness, or a
claim of exhaustive input testing. Review each API's header and implementation
for its exact parameter and failure contract before relying on behavior not
explicitly documented there.

The pre-release top-level `pc_*` and `compare_swap_u32.h` alias-only wrappers and their smoke test were removed. The 30 primary namespaced API headers and tests remain; the GCC Debug/Release matrix above runs on this resulting source revision.
