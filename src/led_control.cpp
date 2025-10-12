#include "led_control.h"

#define LED_PIN 13

void led_init() {
    pinMode(LED_PIN, OUTPUT);
}

void led_set(bool state) {
    digitalWrite(LED_PIN, state ? HIGH : LOW);
}
