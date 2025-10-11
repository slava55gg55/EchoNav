#include "servo.h"

static const int PWM_CHANNEL = 0;
static const int PWM_FREQ = 50;
static const int PWM_RESOLUTION = 16;
static const uint32_t PERIOD_US = 20000;
static uint8_t servoPinGlobal = 255;
static const uint16_t PULSE_MIN_US = 500;
static const uint16_t PULSE_MAX_US = 2500;

void servoInit(uint8_t pin) {
  servoPinGlobal = pin;
  ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(servoPinGlobal, PWM_CHANNEL);
  setServoAngle(0);
}

static void writeAngleToPwm(uint8_t angle) {
  if (servoPinGlobal == 255) return;
  uint32_t pulse_us = (uint32_t)map(angle, 0, 180, PULSE_MIN_US, PULSE_MAX_US);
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
  uint32_t steps = durationMs / stepMs;
  if (steps == 0) steps = 1;
  
  for (uint32_t i = 0; i <= steps; ++i) {
    float t = (float)i / (float)steps;
    float angleF = startAngle + (endAngle - startAngle) * t;
    uint8_t angle = (uint8_t)round(angleF);
    setServoAngle(angle);
    delay(stepMs);
  }
}
