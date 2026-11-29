# Audit register

## Scope

- Public callable functions: 30, inventoried from the installed headers under
  `include/bitvanta/` and matched to the production source list.
- Direct test references: 30/30 in maintained test sources.
- Current post-wrapper-removal host evidence: GCC 16.1.0 strict C99 Debug and Release, each 86/86 CTest entries passed. Current installed-package consumer: NOT RUN.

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
- Clang and MSVC Debug/Release for current post-removal revision: NOT RUN locally.
- ASan and UBSan for current post-removal revision: NOT RUN locally.
- Remote CI: exact post-removal commit `69573b595d23ba2ae82e59f124fa6716af5342bd`, run [46312444981](https://github.com/Vanderhell/bitvanta/actions/runs/46312444981); all 9 jobs failed before steps and were blocked by GitHub account billing/spending-limit status. Remote tests are NOT RUN.
- ESP32-S3 validation and performance/memory measurement: HW NOT VERIFIED /
  NOT MEASURED.

Readiness: PARTIAL; do not treat this record as a release approval.
