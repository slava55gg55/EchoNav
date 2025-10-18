#pragma once
#include <Arduino.h>


// Инициализация сервопривода на указанном пине и канале (0..N-1)
void servoInit(uint8_t pin, uint8_t channel);

// Установить угол сервопривода на указанном канале (0...180)
void setServoAngle(uint8_t channel, uint8_t angle);

// Плавно переместить сервопривод на канале channel от startAngle до endAngle за durationMs миллисекунд.
// stepMs — интервал между шагами (по умолчанию 20 ms).
void sweepSlow(uint8_t channel, uint8_t startAngle, uint8_t endAngle, uint32_t durationMs, uint16_t stepMs = 20);
