# Audit summary

## Public API

- 30 public functions are declared under include/bitvanta/.
- The production C99 library exposes the bit operations, fixed-width sequence transitions, and error-checking operations described in the API reference.
- Each public API has a direct test call in the enabled test sources.

## Host validation

GCC 16.1.0, Clang 22.1.7 (Windows GNU target), and MSVC 19.42.34444 each passed 87/87 CTest entries in Debug and Release with strict warnings. All public headers compile individually as C99 and together as C++98.

## Remaining limits

- ASan and UBSan: NOT RUN.
- ESP32-S3 API-level validation: HW NOT VERIFIED.
- Per-operation timing and isolated flash, static RAM, and stack: NOT MEASURED.
- Direct-call presence is not a proof of complete semantic or exhaustive input coverage.