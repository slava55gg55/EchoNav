#include "servo.h"

#define SERVO_PIN 9

int currentAngle = 90;

void servo_init() {
    pinMode(SERVO_PIN, OUTPUT);
    servo_move(90);
}

void servo_move(int angle) {
    angle = constrain(angle, 0, 180);
    int pulse = map(angle, 0, 180, 500, 2500); // ширина импульса (без Servo.h)
    digitalWrite(SERVO_PIN, HIGH);
    delayMicroseconds(pulse);
    digitalWrite(SERVO_PIN, LOW);
    delay(20);
    currentAngle = angle;
}

void servo_sweep_step(int from, int to, int step) {
    if (from < to) {
        for (int i = from; i <= to; i += step) servo_move(i);
    } else {
        for (int i = from; i >= to; i -= step) servo_move(i);
    }
}

int servo_get_angle() {
    return currentAngle;
}
