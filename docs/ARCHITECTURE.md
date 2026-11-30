# Architecture and integration

## Layout

- `include/bitvanta/`: namespaced public headers.
- `src/`: production implementation units, listed explicitly in CMake.
- The installed include tree contains only namespaced public headers; pre-release alias-only wrappers were removed.
- `tests/`: maintained tests and C/C++ header checks.
- `tests/legacy_compat/`: test-only compatibility headers; not installed.
- `tests/oracle/legacy_modules/`: preserved source and test snapshots used by
  optional validation configurations; not part of production or installation.

## CMake use

```cmake
add_subdirectory(path/to/bitvanta)
target_link_libraries(app PRIVATE Bitvanta::Bitvanta)
```

Installed consumers can use `find_package(Bitvanta CONFIG REQUIRED)` and link
`Bitvanta::Bitvanta`. Tests and optional module checks are controlled with
library-specific `BITVANTA_*` options and are disabled by default when used as
a dependency.

For direct source integration, compile only the required `src/*.c` units and
add `include/` to the include path. Public headers are self-contained and
support C++ linkage. No operating-system or heap service is required by the
library target.
