#include "ultrasonic.h"

static uint8_t TRIG_PIN = 255;
static uint8_t ECHO_PIN = 255;

void ultrasonicInit(uint8_t trigPin, uint8_t echoPin) {
  TRIG_PIN = trigPin;
  ECHO_PIN = echoPin;
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
}

long ultrasonicScan() {
  if (TRIG_PIN == 255 || ECHO_PIN == 255) return 400;
  
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30ms
  long distance = (duration > 0) ? (duration * 0.034 / 2) : 400;
  
  // Фильтр шума
  if (distance < 2 || distance > 400) distance = 400;
  
  return distance;
}
