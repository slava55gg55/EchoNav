#include "button_control.h"

#define BUTTON_PIN 8

bool lastState = false;

void button_init() {
    pinMode(BUTTON_PIN, INPUT_PULLUP);
}

bool button_pressed() {
    bool current = !digitalRead(BUTTON_PIN);
    bool pressed = (current && !lastState);
    lastState = current;
    return pressed;
}

