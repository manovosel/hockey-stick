# BOM — v1 prototype (2 sticks)

Prices and stock as seen 2026-12-11; check before ordering.
Prices and stock may be outdated.

## Order 1 — Mouser.dk (one cart)

| Qty | Part | Mfr. part no. | Mouser no. | Approx. price |
|---|---|---|---|---|
| 2 | Seeed XIAO ESP32S3 (plain, **not** Sense) | 113991114 | 713-113991114 | ~50 kr each |
| 3 | ST STEVAL-MKI251A — LSM6DSV320X adapter board (1 spare) | STEVAL-MKI251A | 511-STEVAL-MKI251A | ~110–130 kr each |
| 2 | Adafruit microSD breakout, 3 V only (SPI/SDIO) | 4682 | 485-4682 | ~30 kr each |
| 2 | Pin headers for XIAO (optional, bench testing only) | 102010490 | — | a few kr |

Estimated total: ~500–600 kr.

Backup distributor: DigiKey.dk (free shipping to Denmark from 340 kr, typically 48 h).

Not used, for reference:
- XIAO ESP32S3 **Sense** (113991115) has an SD slot but is out of stock at Mouser/Farnell and is 15 mm tall with the add-on board.
- RS: STEVAL-MKI251A (358-973) temporarily out of stock.

## Order 2 — local (hobby/RC shop, Elgiganten)

| Qty | Part | Notes |
|---|---|---|
| 2 | LiPo 1S 3.7 V ~500 mAh **with protection circuit** | e.g. size 503035 (5×30×35 mm). Soldered to XIAO BAT pads. Mouser cannot ship LiPo cells outside the US |
| 2 | microSD card 8–32 GB | FAT32 |
| 1 | Silicone wire 28–30 AWG, several colours | Shaft cable |
| 2 | Tactile push button | Power / mark event |
| — | Kapton tape, CA glue / epoxy | Mounting, securing SD card |

## Optional

| Qty | Part | Where | Why |
|---|---|---|---|
| 2 | GY-521 (MPU-6050) | Danish maker shop, ~45 kr | Start firmware before Mouser order arrives. Bench only — clips at ±16 g |
| 1–2 | Adafruit SPI Flash SD Card – XTSD 2 GB | Mouser 485-6038 | SD-NAND on a breakout; compare against microSD for vibration robustness |

## v2 (custom PCB) — later

- LSM6DSV320X bare chip (LGA-14L 2.5×3 mm), assembled by JLCPCB
- SD-NAND chip (XTX XTSD / CS CSNP series) from LCSC, assembled by JLCPCB
