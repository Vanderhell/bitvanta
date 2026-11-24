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

Recorded for the namespaced source revision before commit:

- GCC 16.1.0, strict C99, Debug: 87/87 CTest entries PASS.
- GCC 16.1.0, strict C99, Release: 87/87 CTest entries PASS.
- GCC Release installed package consumer using `find_package`: 1/1 PASS.
- Thirty public headers compile individually as C99; combined public headers
  compile as C++98.
- The maintained test-source call inventory directly references 30/30 public
  functions. This is syntactic coverage evidence; it does not establish that
  each contract has complete boundary, oracle, or property coverage.
- Preserved module test snapshots are included in the 87 CTest entries.

Clang, MSVC, ASan, UBSan, and GitHub Actions for this exact source revision:
NOT RUN. Earlier runs against other revisions are not substituted for these.

Test checks do not rely on `assert()` being enabled: CMake undefines `NDEBUG`
for test targets. The strict warning option applies to library and test
targets.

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
