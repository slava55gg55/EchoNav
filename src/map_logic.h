#pragma once
#include <Arduino.h>

void mapInit(uint8_t scanServoPin, uint8_t trigPin, uint8_t echoPin);
void createBaseMap(uint8_t stepDeg = 2, uint16_t delayMsPerStep = 30);
bool loadBaseMap();
void saveBaseMap();
void clearBaseMap();
bool scanAndCompare(uint8_t stepDeg = 2, uint16_t delayMsPerStep = 25);
void sendBaseMapSummary(uint8_t sampleStep = 10);
void setRotateCallback(void (*rotateFn)(int angle));
bool isBaseMapCreated();
