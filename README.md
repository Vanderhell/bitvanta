# Bitvanta

Bitvanta is a portable C99 library for fixed-width bit manipulation, binary
coding, sequence transforms, and compact embedded data operations. Functions
use caller-owned data and state; the library has no required heap or OS
dependency.

## Capabilities

- Bit fields, masks, bit planes, bit widths, and bitset queries
- Gray-code pointers, permutations, parity, and byte summaries
- Bit stuffing and Hamming-distance utilities
- PRBS and xorshift state transitions
- Watchdog task-mask calculations

The library exports 30 callable functions in headers under `include/bitvanta/`.
See the [API reference](docs/API_REFERENCE.md) for the public declarations.

## Quick start

```c
#include <stdint.h>
#include <bitvanta/bit_insert_u64.h>

int main(void)
{
    uint64_t result;
    if (!bitvanta_bit_insert_u64(UINT64_C(0xFFFF), 4u, 7u, 3u, &result)) {
        return 1;
    }
    return result == UINT64_C(0xFF3F) ? 0 : 2;
}
```

## Build and integrate

Standalone CMake build and tests:

```sh
cmake -S . -B build -DBITVANTA_BUILD_TESTS=ON -DBITVANTA_STRICT_WARNINGS=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

As a subdirectory, link `Bitvanta::Bitvanta`. Installed packages provide
`find_package(Bitvanta CONFIG REQUIRED)`. Direct integration can compile the
needed `src/*.c` unit and add `include/` to the header search path.

## Validation status

- GCC 16.1.0, Clang 22.1.8 Windows GNU, and MSVC 19.42.34444 strict C99:
  Debug and Release each pass 86/86 CTest entries on the post-relocation source.
- Installed `find_package()` consumer: prior revision only; current revision NOT RUN.
- The maintained direct-test inventory calls all 30 public functions; this
  call inventory is not a substitute for complete semantic or oracle review.
- ASan/UBSan and current installed-package consumer: NOT RUN. Check
  [docs/AUDIT.md](docs/AUDIT.md) for the remote Actions result on this commit.
- ESP32-S3 for this revision: **HW NOT VERIFIED**. Per-function cycles and
  isolated flash, static RAM, and stack use: NOT MEASURED.

See [testing](docs/TESTING.md), [performance](docs/PERFORMANCE.md), and
[architecture](docs/ARCHITECTURE.md) for the verification scope and limits.

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
