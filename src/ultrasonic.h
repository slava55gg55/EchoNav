#pragma once
#include <Arduino.h>

void ultrasonicInit(uint8_t trigPin, uint8_t echoPin);
long ultrasonicScan(); // возвращает расстояние в см
