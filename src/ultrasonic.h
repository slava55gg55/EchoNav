#pragma once
#include <Arduino.h>


// Возвращает расстояние в сантиметрах
// Возвращает -1, если нет отклика
float getDistanceCm(uint8_t trigPin, uint8_t echoPin);
