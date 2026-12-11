# Hardware design — v1 prototype

## Requirements

- Teammates must be able to use an instrumented stick **without installing software or using an app**.
- Autonomous local logging (SD card); data retrieved by plugging the stick into a computer over USB.
- Two IMUs with significant separation along the shaft.
- Sensors mounted rigidly: no relative movement that is not real stick motion.
- Electronics (MCU, battery, storage) at the butt end, near the stick cap.

## Architecture

```
 butt end (top)                                             blade end
 ┌──────────────────────────┐
 │ XIAO ESP32-S3            │   SPI bus (~1.3 m, 7 wires)
 │ microSD breakout         │───────────────┬──────────────────────┐
 │ LiPo 500 mAh             │               │                      │
 │ button + LED             │          IMU 1 (top)            IMU 2 (low)
 └──────────────────────────┘        below top hand        near hosel
```

- **MCU:** Seeed XIAO ESP32-S3. Native USB (USB mass-storage for data retrieval), built-in LiPo charger, BLE available later without hardware change.
- **IMU:** ST LSM6DSV320X (×2). Low-g accelerometer ±16 g, high-g accelerometer up to ±320 g, gyroscope up to ±4000 dps. Standard ±16 g IMUs (e.g. MPU-6050) clip during shots.
- **Bus:** both IMUs and the SD card on one SPI bus, separate chip-selects. IMU FIFOs allow a low SPI clock (1–2 MHz), so the long shaft cable is not a problem.
- **Storage:** microSD (v1). Planned for v2: soldered SD-NAND chip (XTX XTSD / CS CSNP class, LGA-8) — same SD protocol, nothing to rattle loose.
- **Power:** 1S LiPo ~500 mAh with protection circuit. Wake-on-motion via IMU interrupt, so no power switch.

### Shaft cable

| Wire | Signal |
|---|---|
| 1 | 3V3 |
| 2 | GND |
| 3 | SCK |
| 4 | MOSI (IMU SDA/SDI) |
| 5 | MISO (IMU SDO) |
| 6 | CS — IMU 2 |
| 7 | INT1 — IMU 2 |

IMU 1 sits close to the electronics and gets its own short CS/INT wires.

### Pin assignment (proposal, confirm when writing firmware)

| XIAO pin | Function |
|---|---|
| D8 | SPI SCK |
| D9 | SPI MISO |
| D10 | SPI MOSI |
| D0 | CS — IMU 1 |
| D1 | CS — IMU 2 |
| D2 | CS — microSD |
| D3 | INT1 — IMU 1 |
| D4 | INT1 — IMU 2 |
| D5 | Button |
| BAT pads (back) | LiPo |

> **Note on D2 (GPIO3):** GPIO3 is an ESP32-S3 strapping pin (JTAG source select). With the
> default eFuses its level at reset is ignored, so it works as the microSD chip-select. **Never
> burn `EFUSE_STRAP_JTAG_SEL` on these boards** — with that eFuse set, the level of GPIO3 at reset
> would switch JTAG to the external JTAG pins. Revisit this pin choice for the v2 custom PCB.

## Estimates

- **Data rate:** 2 IMUs × (gyro + low-g + high-g) at ~1.9 kHz ≈ 80 kB/s ≈ 300 MB/hour.
- **Power:** ~40 mA average (radios off, reduced CPU clock) → ~10 h on 500 mAh.

## Deliberately not in v1

- **Strain sensing.** If added later: HX711 (max 80 SPS) is too slow — a shot loads the stick in tens of ms. Use e.g. ADS1220 (up to 2 kSPS) with a full bridge.
- **RTC.** Sync to video with a known event (e.g. three taps on the ice).
- **BLE.** Hardware supports it; not implemented.
- **Custom PCB.** First tests use the STEVAL-MKI251A adapter boards mounted on the outside of the shaft.

## Open questions

- Inner dimensions of the shaft at the butt end — decides whether the XIAO fits inside or the plug protrudes.
- Actual g-levels and angular rates at both IMU positions — measure in the first ice test before fixing ranges and designing the PCB.
- LSM6DSV320X vs LSM6DSK320X (enhanced vibration immunity) — compare after first data.
- Strain-gauge mounting and production feasibility.
- IMU mounting method inside the shaft for the custom-PCB version.
