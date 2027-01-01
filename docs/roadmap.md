# ARES Rover development roadmap

## Milestone 1 - Manual drive baseline

- [x] ESP32 Wi-Fi access point and browser controller
- [x] UNO differential motor-control firmware
- [x] Forward, reverse, pivot turns, speed control, and stop
- [x] Serial command protocol
- [x] Command-loss timeout
- [ ] Bench-test with the actual motor driver and motors

## Milestone 2 - Hardware integration

- [ ] Confirm exact motor, driver, battery, and board variants
- [ ] Add a physical emergency motor-power disconnect
- [ ] Add battery-voltage monitoring
- [ ] Add ultrasonic or time-of-flight obstacle sensing
- [ ] Add encoder feedback if the motors support it

## Milestone 3 - Telemetry and control

- [ ] Send battery and sensor telemetry to the ESP32
- [ ] Add motor calibration and left/right trim
- [ ] Add connection status and command acknowledgement
- [ ] Add non-blocking obstacle-stop behaviour

## Milestone 4 - Autonomy

- [ ] Define navigation requirements and operating environment
- [ ] Integrate localization and mapping where hardware permits
- [ ] Evaluate terrain perception on recorded data
- [ ] Define a compute platform for inference; the UNO is not suitable for a U-Net model
- [ ] Validate autonomous behaviours in simulation before physical tests

Do not describe the rover as autonomous until sensing, localization, planning, and closed-loop motion control have been implemented and validated.
