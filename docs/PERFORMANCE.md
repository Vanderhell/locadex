# Performance and footprint

## ESP32-S3 validation firmware — 2026-12-08

The Locadex validation firmware ran on an ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0. Its complete application image was 194,736 bytes. The ESP-IDF configuration used its Debug optimization profile. This size includes the runtime and validation harness and is not an isolated Locadex library measurement.

API cycle observations and linked production-source flash/static RAM contributions are reported in the profile section below. Stack usage was not measured.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **944 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `5` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `locadex_grid_direction8_i32` | 100030 | 443 | 418 | 2057 |
| `locadex_morton3_decode_u32` | 333124 | 695 | 43 | 4342 |
| `locadex_morton3_encode_u32` | 233146 | 661 | 41 | 4805 |
| `locadex_voxel_coords_3d_u32` | 23252976 | 423 | 49 | 2492 |
| `locadex_voxel_index_3d_u32` | 23252968 | 165 | 45 | 1640 |
