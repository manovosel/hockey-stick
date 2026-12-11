# First on-ice test

Goal: find out what ranges are actually needed before designing the custom PCB.

## Setup

- 1 stick, 2× STEVAL-MKI251A glued to flat 3D-printed saddles matching the shaft profile, saddles taped firmly to the shaft. Tape alone is not enough — the board must not move relative to the shaft.
- IMU 1 just below the top hand; IMU 2 as low on the shaft as possible without taking puck or board hits. Cover IMU 2 with hockey tape.
- Thin silicone wires soldered directly to the boards (no header pins).
- Check STEVAL-MKI251A user manual for JP1/JP2 settings before first power-up.

## Sensor configuration

- Maximum ranges: gyro ±4000 dps, high-g accelerometer ±320 g, low-g accelerometer ±16 g.
- Full ODR on both IMUs, all channels logged via FIFO.

## Protocol

| Block | Repetitions |
|---|---|
| Sync: 3 taps of the blade on the ice | at start and end of every block |
| Slapshots | 10 |
| Wrist shots | 10 |
| Snap shots | 10 |
| Stickhandling | 2 × 30 s |
| Passes | 10 |

Film the session (phone is enough) for labelling.

## Questions to answer

- Peak acceleration and angular rate at each IMU position, per event type.
- Is the ±320 g channel necessary, or does ±64/±128 g suffice?
- Does the low-g ±16 g channel saturate outside shots?
- Shaft vibration after shots — is it a problem for the data (→ LSM6DSK320X)?
- Does the microSD card survive slapshots without write errors?
