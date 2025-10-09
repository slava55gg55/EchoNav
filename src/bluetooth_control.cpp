#include "bluetooth_control.h"
#include <HardwareSerial.h>

static HardwareSerial *BTSerial = nullptr;

void bluetoothInit(int rxPin, int txPin, uint32_t baud) {
  // Используем Serial2 (ESP32). Если у вас другой MCU, можно заменить на SoftwareSerial.
  BTSerial = &Serial2;
  BTSerial->begin(baud, SERIAL_8N1, rxPin, txPin);
  Serial.println("Bluetooth inited");
  BTSerial->println("BT: ready");
}

void bluetoothLoop() {
  // пусто — чтение делайте через btAvailable() / btReadLine()
}

bool btAvailable() {
  if (!BTSerial) return false;
  return BTSerial->available();
}

String btReadLine() {
  if (!BTSerial) return String();
  return BTSerial->readStringUntil('\n');
}

void btSend(const String &s) {
  if (!BTSerial) return;
  BTSerial->println(s);
  Serial.println("BT-> " + s);
}
