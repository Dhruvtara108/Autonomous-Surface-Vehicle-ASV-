# Rover bring-up test plan

Perform tests in order. Keep the wheels raised until the electrical and command checks pass.

## 1. Board and toolchain

- Upload `firmware/uno/uno.ino` to the UNO.
- Upload `firmware/esp32/esp32.ino` to the ESP32.
- Open the ESP32 serial monitor at 115200 baud.
- Confirm it prints the ARES access point name and IP address.

## 2. Wi-Fi interface

- Connect a phone to the `ARES-Rover` access point.
- Password: `ARESdrive2027` (change it in the ESP32 sketch before deployment).
- Open `http://192.168.4.1`.
- Confirm the control page loads and the speed slider changes the displayed value.

## 3. Motor direction tests

With wheels raised and low speed selected:
- Press and hold FORWARD; both wheels should rotate in the forward direction.
- Release; both motors should stop.
- Repeat for REVERSE, LEFT, and RIGHT.
- Press STOP during movement; both motors should stop.
- If one wheel direction is reversed, correct its motor wiring or polarity configuration.

## 4. Link-loss test

While wheels remain raised, hold a direction and disable the phone's Wi-Fi. The UNO should stop the motors after approximately 750 ms without a valid command.

## 5. Ground test

Only after all previous checks pass, test at low speed on a clear, level surface. Check motor and driver temperature and stop if either becomes unusually hot.

Record board variants, motor supply voltage, driver model, observed behaviour, and any wiring changes in the project log.
