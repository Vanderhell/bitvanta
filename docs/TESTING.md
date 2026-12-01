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

The maintained API names for bit transition, Hamming similarity, and the
PRBS7/15/31 steps no longer carry research-state labels. Preserved oracle
sources keep their original names; CMake applies a private compatibility
mapping when it builds archived snapshot tests.

- GCC 16.1.0 strict C99 Debug: 87/87 CTest entries PASS (includes the
  bit-insert/watchdog differential test).
- GCC 16.1.0 strict C99 Release: 87/87 CTest entries PASS (includes the
  bit-insert/watchdog differential test).
- Thirty namespaced public headers compile individually as C99; the combined
  set compiles as C++98.
- The maintained test-source inventory directly references all 30 public
  functions. This is syntactic coverage, not complete contract or oracle
  coverage.
- Preserved module test snapshots are included in the 87 CTest entries.
- The 31 original module snapshots (118 files) reside under
  `tests/oracle/legacy_modules/`; optional module checks read from this
  test-only tree and do not install archived modules into the library.
- Clang 22.1.7 MSYS2 Windows GNU strict Debug/Release: 87/87 PASS each.
- MSVC 19.42.34444 strict Debug/Release: 87/87 PASS each.
- The optional `bitvanta_module_sources` object target builds with MSVC.
- ASan, UBSan, and current installed-package consumer: NOT RUN. Remote Actions
  for the final commit are recorded in `docs/AUDIT.md`.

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
