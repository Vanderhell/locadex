# Performance and footprint

## ESP32-S3 validation firmware — 2026-12-08

The Locadex validation firmware ran on an ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0. Its complete application image was 194,736 bytes. The ESP-IDF configuration used its Debug optimization profile. This size includes the runtime and validation harness and is not an isolated Locadex library measurement.

Per-API cycles, isolated library flash contribution, static RAM contribution and measured stack usage were not measured. The configured ESP-IDF main-task stack size was 3,584 bytes; this is an allocation setting, not a measured usage or a proven stack bound.
