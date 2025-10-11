#pragma once
#include <Arduino.h>

void servoInit(uint8_t pin);
void setServoAngle(uint8_t angle);
void sweepSlow(uint8_t startAngle, uint8_t endAngle, uint32_t durationMs, uint16_t stepMs = 20);
