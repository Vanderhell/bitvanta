# Audit register

The original 31 module snapshots (118 files) are preserved in
`tests/oracle/legacy_modules/` and archived internally in PrimitiveCore. CMake's
optional module-source and archived-test paths use the test-only location. No
production implementation changed during the relocation.

## Scope

- Public callable functions: 30, inventoried from the installed headers under
  `include/bitvanta/` and matched to the production source list.
- Direct test references: 30/30 in maintained test sources.
- Post-relocation host evidence: GCC 16.1.0, Clang 22.1.8 Windows GNU, and MSVC 19.42.34444 strict Debug/Release each pass 86/86 CTest entries. Current installed-package consumer: NOT RUN.

## Findings

The namespace and build integration changes preserve the existing production
function bodies; the changes rename public identifiers and reorganize headers
and source files. No production algorithm defect was reproduced during this
productization pass. This is not a full independent mathematical audit of all
30 operations.

Four APIs that lacked located direct calls in the maintained test inventory
now have dedicated tests in `tests/bitvanta_missing_apis.c`, including
deterministic reference comparisons and failure-path checks where applicable.

## Outstanding verification

- Full per-API contract/oracle review: PARTIAL.
- ASan and UBSan on the post-relocation revision: NOT RUN locally.
- Remote CI on the post-relocation revision: final run status recorded below after push; earlier run [46312444981](https://github.com/Vanderhell/bitvanta/actions/runs/46312444981) predates the module relocation and was blocked before steps by account billing/spending-limit status.
- ESP32-S3 validation and performance/memory measurement: HW NOT VERIFIED /
  NOT MEASURED.

Readiness: PARTIAL; do not treat this record as a release approval.
