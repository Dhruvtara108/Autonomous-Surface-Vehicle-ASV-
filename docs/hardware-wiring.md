# Hardware wiring

## Assumed hardware

- Arduino UNO (ATmega328P)
- ESP32 development board
- L298N dual H-bridge module or compatible driver
- Two brushed DC gear motors
- Separate motor supply appropriate for the motors and driver
- Regulated USB or 5 V supply for the UNO; a suitable regulated supply for the ESP32

Do not assume the L298N, battery, or motor ratings. Check the labels and datasheets for your exact modules.

## L298N to Arduino UNO

| L298N pin | UNO pin | Function |
| --- | --- | --- |
| ENA | D5 | Left motor PWM |
| IN1 | D7 | Left motor direction |
| IN2 | D8 | Left motor direction |
| ENB | D6 | Right motor PWM |
| IN3 | D9 | Right motor direction |
| IN4 | D10 | Right motor direction |
| GND | GND | Common ground |

Remove the ENA and ENB enable jumpers if you want PWM speed control from D5 and D6. Connect the left motor to OUT1/OUT2 and the right motor to OUT3/OUT4.

Connect the motor supply to the driver's motor-power input according to the module documentation. Do not power the motors from the UNO 5 V pin. Ensure the driver, UNO, ESP32, and motor-supply grounds are common.

## ESP32 to UNO UART

| ESP32 | Arduino UNO | Notes |
| --- | --- | --- |
| GPIO17 / TX2 | D2 / SoftwareSerial RX | ESP32 sends commands to UNO |
| GND | GND | Required common reference |

The current firmware is one-way: leave UNO D3 (SoftwareSerial TX) disconnected. This avoids sending the UNO's 5 V UART signal into the ESP32's 3.3 V input. If you later add a return channel, use a proper 5 V-to-3.3 V level shifter or resistor divider.

ESP32 GPIOs are not 5 V tolerant. Never connect UNO 5 V logic directly to an ESP32 GPIO.

## Pre-power verification

With all supplies disconnected:

- [ ] Confirm motor polarity and identify each motor output pair.
- [ ] Check that no loose strands can bridge adjacent terminals.
- [ ] Verify ENA/ENB jumper configuration matches the intended PWM wiring.
- [ ] Confirm ESP32 TX2 goes to UNO D2, not to a 5 V-tolerant assumption on the ESP32.
- [ ] Confirm the grounds are connected.
- [ ] Check battery polarity and measure its output voltage.
- [ ] Confirm the motor driver's voltage and current limits against motor stall current.
- [ ] Confirm a physical motor-power disconnect is accessible.

## Power and first power-up

Keep motor power disconnected while checking signal wiring. Use regulated supplies suitable for each board; do not feed an unregulated battery directly into the ESP32. Secure the rover so its wheels are lifted off the ground for the first motor test.

Motor current can reset boards or damage wiring if the supply is undersized. Choose the driver and battery based on the motors' stall current, not only their no-load current.
