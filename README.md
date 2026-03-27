# PS2MouseController

Arduino PS/2 mouse direction signal controller.

## Features

- Reads PS/2 mouse movement in remote polling mode.
- Outputs 4 direction signals on digital pins:
  - `UP`: D8
  - `DOWN`: D9
  - `LEFT`: D10
  - `RIGHT`: D11
- Active-low outputs (`LOW` = active, `HIGH` = inactive).
- Direction hold filter to avoid output glitches during continuous movement.
- Heartbeat LED blinking on `LED_BUILTIN`.

## Hardware

- Arduino board (tested target: Pro / Pro Mini ATmega168 16MHz)
- PS/2 mouse
- PS/2 library: `ps2zhuji.h`

Pin mapping in sketch:

- `DATA_PIN`: D5
- `CLOCK_PIN`: D6
- Direction outputs: D8, D9, D10, D11

## Build

Compile with `arduino-cli`:

```bash
arduino-cli compile --fqbn arduino:avr:pro:cpu=16MHzatmega168 PS2MouseController.ino
```

## Flash

Example upload command (adjust port as needed):

```bash
arduino-cli upload -p /dev/ttyUSB0 --fqbn arduino:avr:pro:cpu=16MHzatmega168 PS2MouseController.ino
```

## Notes

- `SIGNAL_HOLD_MS` controls anti-glitch hold time for direction output.
- `HEARTBEAT_INTERVAL_MS` controls heartbeat LED blink interval.
