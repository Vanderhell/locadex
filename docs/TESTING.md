# Testing

## Build and run

The library test suite is registered with CTest. A strict Release build can be configured and run with:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DLOCADEX_BUILD_TESTS=ON -DLOCADEX_STRICT_WARNINGS=ON
cmake --build build --config Release --parallel
ctest --test-dir build --config Release --output-on-failure
```

Use a separate build directory for Debug builds. With a single-configuration generator, set CMAKE_BUILD_TYPE to Debug or Release at configure time. With a multi-configuration generator, select the configuration with --config for build and -C for CTest.

Test cases are maintained in the tests directory. Optional extended or compiler-specific test targets are controlled by the CMake options documented in the root CMakeLists.txt.

## Verified local matrix

On 2026-12-08, GCC 16.1.0, Clang 22.1.8 using the Windows GNU target, and MSVC 19.42.34444.0 passed Debug and Release builds and all 9 registered CTest entries per configuration. Test targets explicitly undefine `NDEBUG`, so `assert()` checks remain active in Release.

## Direct-call coverage and sanitizer validation ? 2026-12-08

- Direct API call scan: 5/5 public callable functions are called from test source compiled into a CTest-registered executable. This records direct call coverage; it is not branch or exhaustive correctness coverage.
- Sanitizers: MSYS2 Clang 22.1.7, Debug, `-fsanitize=address,undefined` ? configure, build and all registered CTest tests passed.

## ESP32-S3 validation — 2026-12-08

The dedicated ESP-IDF harness ran on ESP32-S3 revision v0.2 at 240 MHz with ESP-IDF 5.5.1 and Xtensa GCC 14.2.0. It printed `LOCADEX independent audit tests: 5/5 public APIs, deterministic differential PASS` followed by `LOCADEX_HW_ALL_PASS|passed=3/3|first_failed=0`. The three runner entries include the combined public API audit and focused Morton and voxel tests. This is target execution evidence for those tests, not exhaustive coverage of the full input domain. The application was written only at offset `0x10000`; the bootloader, partition table and NVS were not written.
