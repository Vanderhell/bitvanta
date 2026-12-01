# Audit register

The original 31 module snapshots (118 files) are preserved in
`tests/oracle/legacy_modules/`. CMake's
optional module-source and archived-test paths use the test-only location. No
production implementation changed during the relocation.

## Scope

- Public callable functions: 30, inventoried from the installed headers under
  `include/bitvanta/` and matched to the production source list.
- Direct test references: 30/30 in maintained test sources.
- Current source revision after final API naming: GCC 16.1.0, Clang 22.1.7 MSYS2 Windows GNU, and MSVC 19.42.34444 strict Debug/Release each pass 87/87 CTest entries. Current installed-package consumer: NOT RUN.

## Findings

The namespace and build integration changes preserve the existing production
function bodies; the changes rename public identifiers and reorganize headers
and source files. No production algorithm defect was reproduced during this
productization pass. This is not a full independent mathematical audit of all
30 operations.

Five directly tested operations now use final API names: bit transition,
Hamming similarity, and PRBS7/15/31 steps. Their production expressions did
not change. CMake adapts preserved oracle snapshots to the current symbols so
the archived implementations and tests remain usable without editing them.

Six APIs that lacked located direct calls in the earlier maintained-test scan
now have direct tests: four in `tests/bitvanta_missing_apis.c`, plus
`bitvanta_bit_insert_u64` and `bitvanta_watchdog_task_missing_mask_u32` in
`tests/bit_insert_watchdog_differential.c`. The new test uses independent
per-bit references, covers all 2,080 legal bit ranges, and runs 100,000 seeded
cases for each API. This does not establish exhaustive whole-domain coverage.

## Outstanding verification

- Full per-API contract/oracle review: PARTIAL.
- ASan and UBSan on the post-relocation revision: NOT RUN locally.
- Remote CI on the post-relocation revision: final run status recorded below after push; earlier run [46312444981](https://github.com/Vanderhell/bitvanta/actions/runs/46312444981) predates the module relocation and was blocked before steps by account billing/spending-limit status.
- ESP32-S3 validation and performance/memory measurement: HW NOT VERIFIED /
  NOT MEASURED.

Readiness: PARTIAL; do not treat this record as a release approval.
