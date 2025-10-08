/*

#include <Arduino.h>
#include "servo.h"

// Настрой: поменяй на свой пин если нужно
const uint8_t SERVO_PIN = 27;

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("Servo test start");
  servoInit(SERVO_PIN);
  // Плавный переход 0 -> 180 градусов за 50000 ms (50 s)
  sweepSlow(0, 180, 50000, 20); // последний параметр — шаг в ms (частота обновления)
  Serial.println("Sweep finished");
}

void loop() {
  // Ничего не делаем. Если нужно, можно повторять/открывать дополнительные команды.
  delay(1000);
}

*/

#include "led_control.h"

void setup() {
    setupLed();  // инициализация светодиода
}

void loop() {
    blinkLed(500);  // мигаем каждые 500 мс
}
