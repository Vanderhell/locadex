# Performance and footprint

## ESP32-S3 validation firmware — 2026-12-08

The Locadex validation firmware ran on an ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0. Its complete application image was 194,736 bytes. The ESP-IDF configuration used its Debug optimization profile. This size includes the runtime and validation harness and is not an isolated Locadex library measurement.

Per-API cycles, isolated library flash contribution, static RAM contribution and measured stack usage were not measured. The configured ESP-IDF main-task stack size was 3,584 bytes; this is an allocation setting, not a measured usage or a proven stack bound.

## ESP32-S3 API profiling — 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). The existing hardware validation programs were run with `-finstrument-functions` applied to the library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function’s own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the hardware test set did not reach that API.

The uninstrumented validation link map attributes **944 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `5` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `locadex_grid_direction8_i32` | 100030 | 443 | 418 | 2057 |
| `locadex_morton3_decode_u32` | 333124 | 695 | 43 | 4342 |
| `locadex_morton3_encode_u32` | 233146 | 661 | 41 | 4805 |
| `locadex_voxel_coords_3d_u32` | 23252976 | 423 | 49 | 2492 |
| `locadex_voxel_index_3d_u32` | 23252968 | 165 | 45 | 1640 |
