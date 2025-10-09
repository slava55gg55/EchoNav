#include <Arduino.h>
#include <ESP32Servo.h>
#include "BluetoothSerial.h"

// --- Пины ---
#define SERVO_SCAN_PIN 15      // Серво для сканирования
#define SERVO_ROTATE_PIN 13    // Серво для поворота корпуса
#define TRIG_PIN 4
#define ECHO_PIN 19            // Был 5 — заменили на безопасный
#define BUTTON_PIN 34          // Был 0 — заменили, чтобы не мешал BOOT
#define LED_PIN 2

// --- Глобальные объекты ---
Servo scanServo;
Servo rotateServo;
BluetoothSerial SerialBT;

// --- Прототипы функций ---
void rotateFunction(int angle);
void createBaseMap();
void sendBaseMapSummary(int step);
bool loadBaseMap();
bool saveBaseMap();
void clearBaseMap();
bool scanAndCompare();
bool isBaseMapCreated();

// --- Утилиты ---
void ledBlink(int times);
void ledSet(bool state);

// --- Псевдореализация (заглушки вместо твоих .h файлов) ---
bool mapCreated = false;

void createBaseMap() {
  SerialBT.println("Scanning environment...");
  delay(2000);
  mapCreated = true;
}

void sendBaseMapSummary(int step) {
  SerialBT.println("Map data: [example]");
}

bool loadBaseMap() {
  return mapCreated;
}

bool saveBaseMap() {
  return true;
}

void clearBaseMap() {
  mapCreated = false;
}

bool scanAndCompare() {
  delay(2000);
  return random(0, 2);
}

bool isBaseMapCreated() {
  return mapCreated;
}

// --- LED функции ---
void ledBlink(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }
}

void ledSet(bool state) {
  digitalWrite(LED_PIN, state ? HIGH : LOW);
}

// --- Функция поворота корпуса ---
void rotateFunction(int angle) {
  int safeAngle = constrain(angle, 30, 150);
  rotateServo.write(safeAngle);
  delay(300);
  rotateServo.write(90);
}

// --- SETUP ---
void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_Robot");
  delay(200);

  SerialBT.println("System booting...");

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);

  scanServo.attach(SERVO_SCAN_PIN);
  rotateServo.attach(SERVO_ROTATE_PIN);
  rotateServo.write(90);

  SerialBT.println("Ready. Commands: create, scan, sendmap, clearmap, save, compare, help");
}

// --- LOOP ---
void loop() {
  // --- Обработка кнопки ---
  if (digitalRead(BUTTON_PIN) == HIGH) {
    ledSet(true);
    SerialBT.println("Button pressed - scanning...");
    createBaseMap();
    SerialBT.println("Scan complete!");
    ledSet(false);
    delay(500);
  }

  // --- Обработка Bluetooth команд ---
  if (SerialBT.available()) {
    String cmd = SerialBT.readStringUntil('\n');
    cmd.trim();
    cmd.toLowerCase();

    if (cmd == "create" || cmd == "scan") {
      ledSet(true);
      SerialBT.println("Creating base map...");
      createBaseMap();
      SerialBT.println("Base map created!");
      ledSet(false);

    } else if (cmd == "sendmap") {
      SerialBT.println("Sending map data...");
      sendBaseMapSummary(10);
      SerialBT.println("Map sent!");

    } else if (cmd == "clearmap") {
      clearBaseMap();
      SerialBT.println("Map cleared!");

    } else if (cmd == "save") {
      if (saveBaseMap()) {
        SerialBT.println("Map saved to memory!");
      } else {
        SerialBT.println("Save failed!");
      }

    } else if (cmd == "compare") {
      if (isBaseMapCreated()) {
        ledSet(true);
        SerialBT.println("Comparing with base map...");
        bool found = scanAndCompare();
        SerialBT.println(found ? "Changes detected!" : "No changes.");
        ledSet(false);
      } else {
        SerialBT.println("Error: No base map! Use 'create' first.");
      }

    } else if (cmd == "help") {
      SerialBT.println("Commands:");
      SerialBT.println("  create/scan - Create base map");
      SerialBT.println("  compare - Scan and compare");
      SerialBT.println("  sendmap - Send map data");
      SerialBT.println("  save - Save map to memory");
      SerialBT.println("  clearmap - Clear map");

    } else {
      SerialBT.println("Unknown command. Type 'help'");
    }
  }

  delay(50);
}
