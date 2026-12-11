# HockeyStick

Sensor-instrumented ice-hockey stick prototype: a Seeed XIAO ESP32-S3, two ST LSM6DSV320X
high-g IMUs on one SPI bus along the shaft, and local logging to a microSD card.

## Status

Prototype (v1). The firmware is a boot smoke test only — SPI bus, both IMUs (`WHO_AM_I`) and the
microSD mount. There is no logging pipeline, USB or power management yet. The goal of phase 1 is to
collect real, labelled on-ice motion data; shot classification comes later.

## Repository layout

```
Documents/   design docs, BOM, test plans
firmware/    ESP32-S3 source code
```

- [Documents/README.md](Documents/README.md) — index of the design documents
- [Documents/BOM.md](Documents/BOM.md) — bill of materials for the v1 prototype
- [firmware/README.md](firmware/README.md) — how to build, flash and monitor the firmware

## Building

See [firmware/README.md](firmware/README.md): ESP-IDF v5.3.2, target `esp32s3`, `idf.py build`
from the `firmware/` directory.

## Licence

AGPL-3.0 — see [LICENSE](LICENSE).
