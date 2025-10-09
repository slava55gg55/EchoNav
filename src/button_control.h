#pragma once
#include <Arduino.h>

// Инициализация кнопки (пин с pullup)
void buttonInit(uint8_t pin);
// Проверить, нажата ли кнопка (возвращает true только при новом нажатии)
bool buttonWasPressed();
