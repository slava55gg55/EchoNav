#pragma once
#include <Arduino.h>

void bluetoothInit(int rxPin, int txPin, uint32_t baud = 9600);
void bluetoothLoop(); // вызывать в loop()
bool btAvailable();
String btReadLine();
void btSend(const String &s);
