# Troubleshooting

## Control page does not load

- Confirm the phone is connected to the ESP32 access point, not mobile data or another Wi-Fi network.
- Open `http://192.168.4.1`.
- Check the ESP32 serial monitor at 115200 baud for the access point startup message.
- Confirm the ESP32 board selection and USB serial port in the IDE.

## ESP32 page loads but motors do not move

- Confirm ESP32 GPIO17 (TX2) is connected to UNO D2.
- Confirm a shared ground between ESP32 and UNO.
- Confirm both sketches use 9600 baud for the inter-board UART.
- Confirm UNO is powered and the L298N logic supply is connected as required by its module.
- Confirm motor supply is connected to the driver's motor-power input.
- Check ENA/ENB jumpers and the UNO PWM wiring.

## One wheel moves in the wrong direction

Swap the two wires on that motor's output terminal, with all power disconnected, or invert that motor's direction in the UNO code.

## UNO repeatedly reports command timeout

The ESP32-to-UNO serial link may be disconnected, wired to the wrong pins, or using a mismatched baud rate. The timeout is expected when no movement command is being held.

## Board resets when motors start

Motor startup or stall current may be pulling the supply voltage down or injecting electrical noise. Use a suitable motor supply, adequate wiring, common ground, and appropriate decoupling. Do not power motors from the UNO 5 V pin.
