# Troubleshooting

## Control page does not load

- Confirm the phone is connected to the ESP32 access point, not mobile data or another Wi-Fi network.
- Open `http://192.168.4.1`.
- Check the ESP32 serial monitor at 115200 baud for the access-point startup message.
- Confirm the ESP32 board selection and USB serial port in the IDE.
- Restart the ESP32 and reconnect to its access point.

## ESP32 page loads but motors do not move

- Confirm ESP32 GPIO17 (TX2) is connected to UNO D2.
- Confirm a shared ground between ESP32 and UNO.
- Confirm both sketches use 9600 baud for the inter-board UART.
- Confirm UNO is powered and the H-bridge logic supply is connected as required by its module.
- Confirm motor supply is connected to the driver's motor-power input.
- Check ENA/ENB jumper configuration and UNO PWM wiring.
- Check that the UNO firmware is actually running; a loaded web page alone does not prove the serial link.

## One wheel moves in the wrong direction

Swap the two wires on that motor's output terminal, with all power disconnected, or invert that motor's direction in the UNO code. Retest with wheels raised.

## UNO repeatedly reports command timeout

The ESP32-to-UNO serial link may be disconnected, wired to the wrong pins, or using a mismatched baud rate. The timeout is expected when no movement command is being held. Verify that a movement command is being transmitted before treating the timeout as a fault.

## Board resets when motors start

Motor startup or stall current may be pulling the supply voltage down or injecting electrical noise. Use a suitable motor supply, adequate wiring, common ground, and appropriate decoupling. Do not power motors from the UNO 5 V pin. Check for loose battery terminals and excessive mechanical load.

## Motors run continuously or do not stop on release

- Verify that the web controller sends the stop command on release.
- Check the serial link and UNO command timeout.
- Test the timeout with wheels raised by intentionally interrupting Wi-Fi.
- Disconnect motor power if the rover does not stop as expected; do not rely on software during an uncontrolled motion fault.

## Driver or motor becomes hot

Stop testing and disconnect motor power. Check motor stall current, driver current capability, supply voltage, wiring, wheel binding, and mechanical load. Do not continue testing merely because the component still operates.
