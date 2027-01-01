# ESP32-to-UNO serial protocol

The ESP32 sends newline-terminated ASCII commands to the UNO at **9600 baud, 8 data bits, no parity, 1 stop bit**.

## Format

`<MODE>,<SPEED>\n`

- MODE: one uppercase character.
- SPEED: decimal integer from 0 to 255.
- Newline terminates each command.

| Command | Action | UNO left motor | UNO right motor |
| --- | --- | ---: | ---: |
| F,180 | Forward | +180 | +180 |
| B,180 | Reverse | -180 | -180 |
| L,160 | Pivot left | -160 | +160 |
| R,160 | Pivot right | +160 | -160 |
| S,0 | Stop | 0 | 0 |

Positive motor speed means the configured forward polarity. If the rover travels backwards for F, swap that motor's two output wires or invert that motor's direction in firmware.

## Safety behaviour

The UNO stops both motors when it has not received a valid command for 750 ms. The ESP32 web page repeats the active movement command every 200 ms while a direction control is held. Releasing a control sends S,0.

The timeout is a software safeguard, not a substitute for a physical motor-power disconnect or an independent emergency-stop circuit.
