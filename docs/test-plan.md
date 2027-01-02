# Rover bring-up test plan

Perform tests in order. Keep the wheels raised until the electrical and command checks pass. Record the board variants, supply voltage, driver model, and observations in [the engineering log](engineering-log.md).

## 1. Board and toolchain

- [ ] Compile and upload `firmware/uno/uno.ino` to the UNO.
- [ ] Compile and upload `firmware/esp32/esp32.ino` to the ESP32.
- [ ] Open the ESP32 serial monitor at 115200 baud.
- [ ] Confirm it prints the access-point name and IP address.

**Pass criteria:** both sketches compile and upload without errors; the ESP32 reports its expected AP startup information.

## 2. Wi-Fi interface

- [ ] Connect a phone to the `ARES-Rover` access point.
- [ ] Open `http://192.168.4.1`.
- [ ] Confirm the control page loads.
- [ ] Move the speed slider and verify the displayed value changes.

**Pass criteria:** the page loads repeatedly after reconnecting and the controls respond without a browser error.

## 3. Motor direction tests

With wheels raised and low speed selected:

- [ ] Forward: both wheels rotate in the configured forward direction.
- [ ] Reverse: both wheels rotate in the opposite direction.
- [ ] Left: left and right wheels rotate in opposite directions.
- [ ] Right: wheel directions reverse relative to the left-turn test.
- [ ] Release: both motors stop.
- [ ] Stop: both motors stop while a movement command is active.

**Pass criteria:** each command produces the expected wheel direction and release/stop halts both wheels. Correct polarity with power disconnected if needed.

## 4. Link-loss test

While wheels remain raised, hold a direction and disable the phone's Wi-Fi.

**Pass criteria:** the UNO stops both motors within approximately 750 ms after the last valid command. Repeat at least three times.

## 5. Ground test

Only after all previous checks pass, test at low speed on a clear, level surface. Check motor, driver, wiring, and battery temperature. Stop immediately if components become unusually hot, the controller resets, or movement is erratic.

## Test record

For each run, record:

- Date and firmware revision/commit.
- UNO and ESP32 board variants.
- Motor driver model and motor supply voltage.
- Test performed and observed result.
- Any wiring or calibration changes.
- Pass/fail and follow-up issue.

Do not mark a test as passed unless it was physically performed.
