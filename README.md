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

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
