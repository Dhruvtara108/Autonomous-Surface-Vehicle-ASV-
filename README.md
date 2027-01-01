# ARES Autonomous Surface Vehicle

An experimental two-motor rover platform with an ESP32 Wi-Fi controller and Arduino UNO motor-control firmware.

## Initial milestone

This repository starts with a safe, manually controlled rover baseline:
- ESP32 hosts a local Wi-Fi access point and browser control panel.
- Arduino UNO receives commands over UART and drives a dual H-bridge motor driver.
- Differential drive supports forward, reverse, pivot-left, pivot-right, and stop.
- A firmware watchdog stops the motors if valid commands stop arriving.

See [hardware wiring](docs/hardware-wiring.md) before connecting anything. The default hardware profile is an L298N-compatible driver and two brushed DC motors. Pin assignments are documented and can be changed in the sketches.
