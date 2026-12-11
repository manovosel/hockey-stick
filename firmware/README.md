# HockeyStick v1 firmware

Boot smoke test only: one SPI bus, both LSM6DSV320X IMUs (WHO_AM_I), microSD mount and a boot
counter in `/sdcard/boot.txt`. No logging pipeline, USB or power management yet.

## ESP-IDF version

Built and verified with **ESP-IDF v5.3.2** (stable v5.x), target `esp32s3`.

## Build

```sh
. $HOME/esp/esp-idf/export.sh
cd firmware
idf.py build
```

The target comes from `sdkconfig.defaults` (`CONFIG_IDF_TARGET="esp32s3"`); no `idf.py set-target`
is needed. Only `sdkconfig.defaults` is committed — `sdkconfig` and `build/` are generated and
git-ignored.

## Flash and monitor

```sh
idf.py -p /dev/ttyACM0 flash monitor     # XIAO ESP32-S3 shows up as a native USB CDC device
```

Expected output (one line each, missing hardware only logs FAIL and continues):

```
I (xx) boot: SPI bus: OK
I (xx) boot: IMU 1: OK, WHO_AM_I 0x73
I (xx) boot: IMU 2: OK, WHO_AM_I 0x73
I (xx) boot: SD: OK, /sdcard/boot.txt = 1
```

## Pins

Defined in `main/board.h`, taken from `Documents/hardware-design.md`.

| XIAO pin | GPIO | Function |
|---|---|---|
| D8 | GPIO7 | SPI SCK |
| D9 | GPIO8 | SPI MISO |
| D10 | GPIO9 | SPI MOSI |
| D0 | GPIO1 | CS — IMU 1 |
| D1 | GPIO2 | CS — IMU 2 |
| D2 | GPIO3 | CS — microSD (strapping pin, see note) |
| D3 | GPIO4 | INT1 — IMU 1 (not used yet) |
| D4 | GPIO5 | INT1 — IMU 2 (not used yet) |
| D5 | GPIO6 | Button (not used yet) |

Note: D2 = GPIO3 is an ESP32-S3 strapping pin (JTAG source select). It is ignored with the default
eFuses; never burn `EFUSE_STRAP_JTAG_SEL`. Revisit for the v2 PCB.

## Bus details

- Host `SPI2_HOST` (SPI0/1 belong to flash/PSRAM); SCK/MISO/MOSI are routed through the GPIO matrix.
- IMUs: SPI mode 3, 1 MHz, read command `0x80 | reg`, `WHO_AM_I` (0x0F) expected `0x73`
  (ST LSM6DSV320X datasheet DS14623 Rev 3, §9.13).
- microSD: `sdspi` on the same bus, own CS, FAT via `esp_vfs_fat_sdspi_mount`, never formatted
  automatically.
