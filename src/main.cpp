#include <Arduino.h>
#include <BluetoothSerial.h>

#include "servo.h"
#include "ultrasonic.h"

BluetoothSerial BT;

const uint8_t SERVO_PIN_ECHO = 18;
const uint8_t SERVO_PIN_FLAT = 19;
const uint8_t TRIG_PIN  = 15;
const uint8_t ECHO_PIN  = 4;
const uint8_t BOOT_BUTTON = 0;

int rangeObjectMap[2];
int ultrasonicRotationDeg = 90;
int averageValueDeg = 90;
bool leftOrRight = false; // false - right, true - left
int distance;
int baseMap[181];
int objectMap[181];
bool stopped = false;


void setup() {
  Serial.begin(115200);
  delay(100);

  if (!BT.begin("ESP32_SLAVA")) {
    Serial.println("Bluetooth init failed!");
    while (true);
  }

  Serial.println("Bluetooth started. Waiting for connection...");

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.println("Ultrasonic start");

  servoInit(SERVO_PIN_ECHO, 0);
  servoInit(SERVO_PIN_FLAT, 1);
  Serial.println("Servo start");

  pinMode(BOOT_BUTTON, INPUT_PULLUP);
  Serial.println("Setup complete");

  for(int i; i < 181; i++){
    setServoAngle(0, i);
    delay(50);
    distance = getDistanceCm(TRIG_PIN, ECHO_PIN) - 5;
    delay(50);
    baseMap[i] = distance;
    BT.printf("%d,%d\n", i, distance);
  }
  Serial.println("Base map complete");
}

void loop() {
  if (stopped) delay(1000000);
  if (leftOrRight) {ultrasonicRotationDeg -= 1;} else {ultrasonicRotationDeg += 1;}

  setServoAngle(0, ultrasonicRotationDeg);
  delay(50);
  distance = getDistanceCm(TRIG_PIN, ECHO_PIN);
  delay(50);
  BT.printf("%d,%d\n", ultrasonicRotationDeg, distance);

  if (distance - baseMap[ultrasonicRotationDeg] < 0 && distance != -1) {
    objectMap[ultrasonicRotationDeg] = distance;
  } else {
    objectMap[ultrasonicRotationDeg] = 0;
  }

  if (objectMap[ultrasonicRotationDeg] == 0 && objectMap[ultrasonicRotationDeg + 1] && objectMap[ultrasonicRotationDeg + 2] && leftOrRight or ultrasonicRotationDeg == 180) {
    leftOrRight = false;
    rangeObjectMap[0] = ultrasonicRotationDeg;
  } else if (objectMap[ultrasonicRotationDeg] == 0 && objectMap[ultrasonicRotationDeg - 1] && objectMap[ultrasonicRotationDeg - 2] && !leftOrRight or ultrasonicRotationDeg == 0) {
    leftOrRight = true;
    rangeObjectMap[1] = ultrasonicRotationDeg;
  }
  
  averageValueDeg = ((rangeObjectMap[1] - rangeObjectMap[0]) / 2 ) + rangeObjectMap[0];
  setServoAngle(1, averageValueDeg);

  if (digitalRead(BOOT_BUTTON) == LOW) {
    Serial.println("Button pressed, movement servo...");
    sweepSlow(0, ultrasonicRotationDeg, 90, 2000);
    sweepSlow(1, averageValueDeg, 90, 2000);
    Serial.println("Sleeping");
    delay(500);
    esp_deep_sleep_start();
  }

  Serial.println("Loop complete");
}
