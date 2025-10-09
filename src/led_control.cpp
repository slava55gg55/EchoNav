#include "led_control.h"

const int LED_PIN = LED_BUILTIN;  // встроенный светодиод
static unsigned long previousMillis = 0;
static bool ledState = false;

void setupLed() {
	pinMode(LED_PIN, OUTPUT);
}

void blinkLed(unsigned long delayMs) {
	unsigned long currentMillis = millis();
	if (currentMillis - previousMillis >= delayMs) {
		previousMillis = currentMillis;
		ledState = !ledState;
		digitalWrite(LED_PIN, ledState);
	}
}
