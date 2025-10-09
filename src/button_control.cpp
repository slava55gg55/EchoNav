#include "button_control.h"

static uint8_t BUTTON_PIN = 255;
static unsigned long lastDebounceTime = 0;
static const unsigned long debounceDelay = 50;
static bool lastState = HIGH;
static bool lastStableState = HIGH;

void buttonInit(uint8_t pin) {
  BUTTON_PIN = pin;
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  lastState = digitalRead(BUTTON_PIN);
  lastStableState = lastState;
  lastDebounceTime = millis();
}

bool buttonWasPressed() {
  if (BUTTON_PIN == 255) return false;
  bool reading = digitalRead(BUTTON_PIN);
  if (reading != lastState) {
    lastDebounceTime = millis();
  }
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != lastStableState) {
      lastStableState = reading;
      if (lastStableState == LOW) {
        lastState = reading;
        return true; // новое нажатие (active LOW)
      }
    }
  }
  lastState = reading;
  return false;
}
