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

Positive motor speed means the configured forward polarity. If the rover travels backwards for F, swap that motor's two output wires or invert that motor's direction in firmware, with power disconnected before rewiring.

## Command handling expectations

- Send one complete command per line.
- Keep the speed value in the inclusive range 0–255.
- Use uppercase mode characters exactly as shown.
- Send `S,0` when the user releases a movement control.
- Do not treat a browser-side button release as a hardware emergency stop.

The current web controller repeats the active movement command while a direction control is held. The UNO stops both motors when it has not received a valid command for 750 ms.

## Safety behaviour and limitations

The timeout limits continued motion after loss of the command stream, but it is not a substitute for a physical motor-power disconnect or an independent emergency-stop circuit. Test timeout behaviour with the wheels raised before any ground test.

A future protocol revision should add an acknowledgement/telemetry channel, explicit protocol versioning, and a checksum if the link becomes bidirectional or noisy.
