#include "Ultrasonic.h"


float getDistanceCm(uint8_t trigPin, uint8_t echoPin) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    uint32_t start = micros();
    while (digitalRead(echoPin) == LOW) {
        if (micros() - start > 30000) return -1; // таймаут ожидания эха
    }

    uint32_t echoStart = micros();
    while (digitalRead(echoPin) == HIGH) {
        if (micros() - echoStart > 30000) return -1; // таймаут эха
    }

    uint32_t duration = micros() - echoStart;
    return duration / 58.0f; // см
}
