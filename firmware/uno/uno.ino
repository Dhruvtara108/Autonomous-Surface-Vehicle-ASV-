/*
 * ARES Rover - Arduino UNO motor controller
 *
 * Receives one-line commands from ESP32 over SoftwareSerial:
 *   F,180  forward
 *   B,180  reverse
 *   L,160  pivot left
 *   R,160  pivot right
 *   S,0    stop
 *
 * The motor outputs stop automatically if no valid command arrives
 * for COMMAND_TIMEOUT_MS. Test with wheels lifted before ground use.
 */

#include <Arduino.h>
#include <SoftwareSerial.h>
#include <stdlib.h>
#include <string.h>

constexpr uint8_t ESP_RX_PIN = 2;  // Connect to ESP32 GPIO17 / TX2
constexpr uint8_t ESP_TX_PIN = 3;  // Unused; leave disconnected

constexpr uint8_t LEFT_EN  = 5;   // PWM
constexpr uint8_t LEFT_IN1 = 7;
constexpr uint8_t LEFT_IN2 = 8;
constexpr uint8_t RIGHT_EN  = 6;  // PWM
constexpr uint8_t RIGHT_IN1 = 9;
constexpr uint8_t RIGHT_IN2 = 10;

constexpr unsigned long COMMAND_TIMEOUT_MS = 750;
constexpr size_t COMMAND_BUFFER_SIZE = 16;

SoftwareSerial espSerial(ESP_RX_PIN, ESP_TX_PIN);
char commandBuffer[COMMAND_BUFFER_SIZE];
size_t commandLength = 0;
unsigned long lastCommandMs = 0;
bool motorsAreStopped = true;

void setMotor(uint8_t enablePin, uint8_t in1, uint8_t in2, int16_t speed) {
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
  } else if (speed < 0) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
  } else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
  }

  analogWrite(enablePin, abs(speed));
}

void drive(int16_t leftSpeed, int16_t rightSpeed) {
  setMotor(LEFT_EN, LEFT_IN1, LEFT_IN2, leftSpeed);
  setMotor(RIGHT_EN, RIGHT_IN1, RIGHT_IN2, rightSpeed);
  motorsAreStopped = (leftSpeed == 0 && rightSpeed == 0);
}

void stopMotors() {
  drive(0, 0);
}

void processCommand(char *line) {
  if (line[0] == '\0') return;

  const char mode = line[0];
  int speed = 0;

  if (mode != 'S') {
    if (line[1] != ',') return;
    speed = atoi(line + 2);
    speed = constrain(speed, 0, 255);
  }

  switch (mode) {
    case 'F': drive(speed, speed); break;
    case 'B': drive(-speed, -speed); break;
    case 'L': drive(-speed, speed); break;
    case 'R': drive(speed, -speed); break;
    case 'S': stopMotors(); break;
    default: return;
  }

  lastCommandMs = millis();
  Serial.print(F("Command accepted: "));
  Serial.println(line);
}

void readEsp32Commands() {
  while (espSerial.available() > 0) {
    const char incoming = static_cast<char>(espSerial.read());

    if (incoming == '\r') continue;

    if (incoming == '\n') {
      commandBuffer[commandLength] = '\0';
      processCommand(commandBuffer);
      commandLength = 0;
    } else if (commandLength < COMMAND_BUFFER_SIZE - 1) {
      commandBuffer[commandLength++] = incoming;
    } else {
      // Discard an overlong line instead of parsing a truncated command.
      commandLength = 0;
    }
  }
}

void setup() {
  pinMode(LEFT_EN, OUTPUT);
  pinMode(LEFT_IN1, OUTPUT);
  pinMode(LEFT_IN2, OUTPUT);
  pinMode(RIGHT_EN, OUTPUT);
  pinMode(RIGHT_IN1, OUTPUT);
  pinMode(RIGHT_IN2, OUTPUT);

  stopMotors();
  Serial.begin(115200);
  espSerial.begin(9600);
  lastCommandMs = millis();

  Serial.println(F("ARES UNO motor controller ready"));
}

void loop() {
  readEsp32Commands();

  if (!motorsAreStopped && millis() - lastCommandMs > COMMAND_TIMEOUT_MS) {
    stopMotors();
    Serial.println(F("Command timeout: motors stopped"));
  }
}
