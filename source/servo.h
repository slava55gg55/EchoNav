#pragma once
#include <Arduino.h>

/**
 * Инициализация сервопривода на указанном пине.
 * Подходит для ESP32 (использует ledc).
 */
void servoInit(uint8_t pin);

/**
 * Установить угол сервопривода (0..180).
 */
void setServoAngle(uint8_t angle);

/**
 * Плавно переместить сервопривод от startAngle до endAngle за durationMs миллисекунд.
 * stepMs — интервал между шагами (по умолчанию 20 ms).
 */
void sweepSlow(uint8_t startAngle, uint8_t endAngle, uint32_t durationMs, uint16_t stepMs = 20);
