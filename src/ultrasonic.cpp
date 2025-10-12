#include "ultrasonic.h"

#define TRIG_PIN 6
#define ECHO_PIN 7

void ultrasonic_init() {
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
}

float ultrasonic_scan() {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH, 30000); // ожидание до 30мс
    float distance = duration * 0.0343 / 2; // см
    return distance;
}
