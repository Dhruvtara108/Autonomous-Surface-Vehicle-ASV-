# Rover safety checklist

## Before applying power

- [ ] Confirm motor voltage and stall current from the motor datasheet.
- [ ] Confirm the driver supports the motor supply voltage and stall current.
- [ ] Check battery polarity and voltage with a multimeter.
- [ ] Ensure motor supply ground, UNO ground, and ESP32 ground are common.
- [ ] Remove L298N ENA/ENB jumpers when using UNO PWM pins D5/D6.
- [ ] Do not connect UNO 5 V TX to an ESP32 GPIO.
- [ ] Keep the motor power switch accessible.

## First movement test

1. Raise the rover so both drive wheels are clear of the ground.
2. Start with a low speed setting.
3. Test stop before testing movement.
4. Test forward and reverse briefly.
5. Test each turn direction and verify wheel polarity.
6. Disconnect Wi-Fi and confirm the UNO watchdog stops the motors.
7. Only then test on a clear, level surface at low speed.

## Operating limits

This is a manual-drive prototype. It has no obstacle detection, autonomous navigation, geofencing, or hardware safety relay. Do not operate near people, animals, roads, stairs, water, or fragile equipment. Do not leave the rover powered and unattended.

The software stop command and watchdog do not replace a physical emergency disconnect.
