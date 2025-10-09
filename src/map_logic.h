#pragma once
#include <Arduino.h>

// Инициализация модуля карт
void mapInit(uint8_t scanServoPin /*пин серво для сканирования*/, uint8_t trigPin, uint8_t echoPin);

// Создать/пересоздать базовую карту (скан 0..179 или шагом)
void createBaseMap(uint8_t stepDeg = 2, uint16_t delayMsPerStep = 30);

// Загрузить карту из памяти (EEPROM/Preferences)
bool loadBaseMap();

// Сохранить базовую карту в памяти
void saveBaseMap();

// Очистить базовую карту (и память)
void clearBaseMap();

// Сканировать и сравнить с базой, при обнаружении человека вызвать callback
// Возвращает true если что-то обнаружено
bool scanAndCompare(uint8_t stepDeg = 2, uint16_t delayMsPerStep = 25);

// Отправить базовую карту по bluetooth (выводит значения каждые N градусов)
void sendBaseMapSummary(uint8_t sampleStep = 10);

// Задать функцию которая будет поворачивать корпус робота к нужному углу (angle 0..179).
// Это callback реализуется в main (там вы решаете каким серво управлять).
void setRotateCallback(void (*rotateFn)(int angle));

// Проверка: есть ли базовая карта
bool isBaseMapCreated();
