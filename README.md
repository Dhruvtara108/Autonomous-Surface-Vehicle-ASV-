# ARES Autonomous Surface Vehicle

An experimental two-motor rover platform with an ESP32 Wi-Fi controller and Arduino UNO motor-control firmware.

## Architecture

- **ESP32:** creates the `ARES-Rover` Wi-Fi access point and serves a mobile-friendly browser controller.
- **Arduino UNO:** receives commands over UART and controls two DC motors through an L298N-compatible dual H-bridge.
- **Drive model:** differential drive with forward, reverse, pivot-left, pivot-right, adjustable speed, and stop.
- **Fail-safe:** the UNO stops both motors if no valid command arrives for 750 ms.

## Repository layout

```text
.
├── firmware/
│   ├── esp32/esp32.ino       # Wi-Fi access point and web controller
│   └── uno/uno.ino           # Differential motor controller
└── docs/
    ├── hardware-wiring.md    # Pin mapping, power and UART wiring
    ├── serial-protocol.md    # ESP32-to-UNO command format
    ├── safety.md             # Electrical and motion safety
    ├── test-plan.md          # Bench and ground test sequence
    ├── troubleshooting.md   # Common bring-up problems
    └── roadmap.md            # Planned engineering milestones
```

## Hardware profile

The default pin mapping assumes:
- Arduino UNO (ATmega328P)
- ESP32 development board
- L298N-compatible dual H-bridge
- Two brushed DC gear motors

Read [hardware wiring](docs/hardware-wiring.md) before connecting hardware. Verify the voltage and stall-current ratings of the actual motors, driver, and battery; do not assume all L298N modules or motor supplies are identical.

## Upload and operate

1. Upload `firmware/uno/uno.ino` to the Arduino UNO.
2. Upload `firmware/esp32/esp32.ino` to the ESP32.
3. Wire ESP32 GPIO17 (TX2) to UNO D2 and connect their grounds.
4. Wire the UNO motor pins to the L298N as documented in the wiring guide.
5. Power the logic boards and motor driver from appropriate supplies.
6. Connect a phone to Wi-Fi network `ARES-Rover`.
7. Enter password `ARESdrive2027` and open `http://192.168.4.1`.
8. Raise the wheels for initial direction and stop tests.

Change the access-point password in the ESP32 sketch before field use. The browser controller sends commands while a direction is held; the UNO has a 750 ms command timeout.

## Controls

| Control | Action |
| --- | --- |
| Forward / W | Drive forward |
| Reverse / S | Drive backward |
| Left / A | Pivot left |
| Right / D | Pivot right |
| Stop / Space | Stop both motors |
| Speed slider | Set PWM command from 0 to 255 |

## Safety and current limitations

This is a **manual-drive firmware baseline**, not a finished autonomous rover. It has no obstacle detection, localization, autonomous planning, or hardware emergency-stop circuit. Software stop and communication timeout do not replace a physical motor-power disconnect.

Keep the wheels raised for first tests. Do not power motors from the UNO 5 V pin. Follow [the safety checklist](docs/safety.md) and [test plan](docs/test-plan.md).

## Next milestones

See [the development roadmap](docs/roadmap.md) for hardware integration, telemetry, sensing, closed-loop control, and autonomy work.
