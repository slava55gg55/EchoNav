#include "servo.h"

// Настройки PWM для ESP32
static const int PWM_CHANNEL = 0;
static const int PWM_FREQ = 50;         // 50 Hz — стандарт для сервоприводов
static const int PWM_RESOLUTION = 16;   // разрешение duty (0..65535)
static const uint32_t PERIOD_US = 20000; // 20 ms period (50 Hz)

static uint8_t servoPinGlobal = 255;

// Диапазон импульсов (в микросекундах). Подбей под свой сервопривод при необходимости.
static const uint16_t PULSE_MIN_US = 500;   // угол 0°
static const uint16_t PULSE_MAX_US = 2500;  // угол 180°

void servoInit(uint8_t pin) {
	servoPinGlobal = pin;
	// Настраиваем ledc
	ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
	ledcAttachPin(servoPinGlobal, PWM_CHANNEL);
	// Установим нейтральный угол (0)
	setServoAngle(0);
}

/** Вспомагательная: перевод угла в duty и выдача на ledc */
static void writeAngleToPwm(uint8_t angle) {
	if (servoPinGlobal == 255) return; // не инициализировано

	// Клаcсическая линейная маппинг: angle 0..180 -> pulse_us PULSE_MIN_US..PULSE_MAX_US
	uint32_t pulse_us = (uint32_t)map(angle, 0, 180, PULSE_MIN_US, PULSE_MAX_US);

	// Переводим микросекунды в duty по разрешению
	uint32_t maxDuty = (1u << PWM_RESOLUTION) - 1u;
	uint32_t duty = (uint32_t)((uint64_t)pulse_us * maxDuty / PERIOD_US);

	ledcWrite(PWM_CHANNEL, duty);
}

void setServoAngle(uint8_t angle) {
	if (angle > 180) angle = 180;
	writeAngleToPwm(angle);
}

void sweepSlow(uint8_t startAngle, uint8_t endAngle, uint32_t durationMs, uint16_t stepMs) {
	if (stepMs == 0) stepMs = 20;
	// Количество шагов (целое)
	uint32_t steps = durationMs / stepMs;
	if (steps == 0) steps = 1;

	// Используем float для плавности
	for (uint32_t i = 0; i <= steps; ++i) {
		float t = (float)i / (float)steps; // 0..1
		float angleF = startAngle + (endAngle - startAngle) * t;
		uint8_t angle = (uint8_t)round(angleF);
		setServoAngle(angle);
		delay(stepMs);
	}
}
