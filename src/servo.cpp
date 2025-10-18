#include "servo.h"

static const int PWM_CHANNEL = 0;
static const int PWM_FREQ = 50;         // 50 Hz — стандарт для сервоприводов
static const int PWM_RESOLUTION = 16;   // разрешение duty (0..65535)
static const uint32_t PERIOD_US = 20000; // 20 ms period (50 Hz)

static const int MAX_SERVOS = 2;
static uint8_t servoPin[MAX_SERVOS] = {255, 255};

// Диапазон импульсов в микросекундах
static const uint16_t PULSE_MIN_US = 700;   // угол 0°
static const uint16_t PULSE_MAX_US = 2500;  // угол 180°


void servoInit(uint8_t pin, uint8_t channel) {
    if (channel >= MAX_SERVOS) return;

    // Настраиваем ledc для указанного канала
	ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
    ledcAttachPin(servoPin[channel], channel);

	setServoAngle(channel, 90);
}

// Вспомогательная, перевод угла в duty и выдача на ledc для конкретного канала
static void writeAngleToPwmChannel(uint8_t channel, uint8_t angle) {
    if (channel >= MAX_SERVOS) return;
    if (servoPin[channel] == 255) return;

    uint32_t pulse_us = (uint32_t)map(angle, 0, 180, PULSE_MIN_US, PULSE_MAX_US);
    uint32_t maxDuty = (1u << PWM_RESOLUTION) - 1u;
    uint32_t duty = (uint32_t)((uint64_t)pulse_us * maxDuty / PERIOD_US);

    ledcWrite(channel, duty);
}

void setServoAngle(uint8_t channel, uint8_t angle) {
    if (channel >= MAX_SERVOS) return;
    if (angle > 180) angle = 180;
    writeAngleToPwmChannel(channel, angle);
}

void sweepSlow(uint8_t channel, uint8_t startAngle, uint8_t endAngle, uint32_t durationMs, uint16_t stepMs) {
    if (channel >= MAX_SERVOS) return;
    if (stepMs == 0) stepMs = 20;
    
    uint32_t steps = durationMs / stepMs;
    if (steps == 0) steps = 1;

    for (uint32_t i = 0; i <= steps; ++i) {
        float t = (float)i / (float)steps; // 0..1
        float angleF = startAngle + (endAngle - startAngle) * t;
        uint8_t angle = (uint8_t)round(angleF);
        setServoAngle(channel, angle);
        delay(stepMs);
    }
}