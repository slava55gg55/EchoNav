#include <Arduino.h>
#include "servo.h"            // твой модуль сервопривода (предполагается, что он есть)
#include "led_control.h"      // твой led модуль
#include "ultrasonic.h"
#include "map_logic.h"
#include "bluetooth_control.h"
#include "button_control.h"

// Пины (настроить под твой ESP32/плату)
#define SERVO_SCAN_PIN 15
#define TRIG_PIN 4
#define ECHO_PIN 5
#define BT_RX_PIN 16
#define BT_TX_PIN 17
#define BUTTON_PIN 0
#define LED_PIN 2

// В этом примере мы управляем только сканирующим серво через ваш servo API.
// Если у вас есть второй серво для поворота корпуса — реализуйте rotateFunction,
// в котором вы проинициализируете другой серво и поворачиваете его (или используйте другой способ).
void rotateFunction(int angle) {
  // Преобразуем angle (0..179) в значение для сервопривода корпуса; можно ограничить диапазон
  int safeAngle = map(angle, 0, 179, 30, 150);
  // Если вы хотите использовать отдельный серво для корпуса, инициализируйте его где-нибудь в setup
  // и используйте setServoAngle(safeAngle) для него (если ваша servo библиотека поддерживает два серво —
  // в противном случае создайте другой API).
  setServoAngle(safeAngle); // ВНИМАНИЕ: это управляет текущим "активным" серво в вашей реализации.
  delay(300);
  setServoAngle(90);
}

void setup() {
  Serial.begin(115200);
  delay(200);
  btSend("System booting...");

  // init modules
  bluetoothInit(BT_RX_PIN, BT_TX_PIN, 9600);
  buttonInit(BUTTON_PIN);
  ledInit(LED_PIN);

  // Серво: инициализируйте сканирующий серво (ваша реализация servoInit)
  servoInit(SERVO_SCAN_PIN);

  // ultrasonic + map
  mapInit(SERVO_SCAN_PIN, TRIG_PIN, ECHO_PIN);
  setRotateCallback(rotateFunction);

  // Попробуем загрузить карту из памяти (если есть)
  if (loadBaseMap()) {
    btSend("Loaded base map from memory.");
  } else {
    btSend("No saved base map. Use BT command 'create' to build it.");
  }

  btSend("Ready. Commands: create, scan, sendmap, clearmap, stop, start.");
}

bool running = true;

void loop() {
  // Обработка кнопки — переключаем running
  if (buttonWasPressed()) {
    running = !running;
    btSend(String("running: ") + (running ? "1" : "0"));
  }

  // проверить команды BT
  if (btAvailable()) {
    String cmd = btReadLine();
    cmd.trim();
    if (cmd == "create") {
      createBaseMap();
    } else if (cmd == "sendmap") {
      sendBaseMapSummary(10);
    } else if (cmd == "clearmap") {
      clearBaseMap();
    } else if (cmd == "scan") {
      scanAndCompare();
    } else if (cmd == "start") {
      running = true;
    } else if (cmd == "stop") {
      running = false;
    } else if (cmd == "save") {
      saveBaseMap();
    }
  }

  // основной рабочий режим
  if (running && isBaseMapCreated()) {
    bool found = scanAndCompare();
    if (!found) {
      // ничего не найдено — можно добавить поведение (патруль, пауза)
      delay(200);
    }
  } else {
    delay(200);
  }
}

