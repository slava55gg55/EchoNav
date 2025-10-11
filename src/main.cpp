#include <Arduino.h>
#include <ESP32Servo.h>       // ← ДОБАВЛЕНО для второго серво
#include "servo.h"            
#include "led_control.h"      
#include "ultrasonic.h"
#include "map_logic.h"
#include "bluetooth_control.h"
#include "button_control.h"

// Пины
#define SERVO_SCAN_PIN 15      // Серво для сканирования
#define SERVO_ROTATE_PIN 13    // Серво для поворота корпуса
#define TRIG_PIN 4
#define ECHO_PIN 5
#define BT_RX_PIN 16
#define BT_TX_PIN 17
#define BUTTON_PIN 0
#define LED_PIN 2

// Второй серво для поворота корпуса
Servo rotateServo;

// Callback для поворота корпуса
void rotateFunction(int angle) {
  int safeAngle = constrain(angle, 30, 150);
  rotateServo.write(safeAngle);
  delay(300);
  rotateServo.write(90);  // Возврат в центр
}

void setup() {
  Serial.begin(115200);
  delay(200);
  
  btSend("System booting...");
  
  // Инициализация модулей
  bluetoothInit(BT_RX_PIN, BT_TX_PIN, 9600);
  buttonInit(BUTTON_PIN);
  
  // LED (простая инициализация встроенного светодиода)
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  // Серво для сканирования (через твой servo.h)
  servoInit(SERVO_SCAN_PIN);
  
  // Серво для поворота корпуса (отдельно через ESP32Servo)
  rotateServo.attach(SERVO_ROTATE_PIN);
  rotateServo.write(90);  // Начальная позиция
  
  // Инициализация карты (НЕ инициализирует серво)
  mapInit(SERVO_SCAN_PIN, TRIG_PIN, ECHO_PIN);
  setRotateCallback(rotateFunction);
  
  // Попытка загрузить карту из памяти
  if (loadBaseMap()) {
    btSend("Loaded base map from memory.");
    // Мигание LED - 2 раза
    for (int i = 0; i < 2; i++) {
      digitalWrite(LED_PIN, HIGH);
      delay(200);
      digitalWrite(LED_PIN, LOW);
      delay(200);
    }
  } else {
    btSend("No saved map. Use 'create' command.");
    // Мигание LED - 1 раз
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
  }
  
  btSend("Ready. Commands: create, scan, sendmap, clearmap, save, help");
}

void loop() {
  // 1. Обработка кнопки - запуск сканирования
  if (buttonWasPressed()) {
    digitalWrite(LED_PIN, HIGH);
    btSend("Button pressed - scanning...");
    createBaseMap();
    btSend("Scan complete!");
    digitalWrite(LED_PIN, LOW);
  }
  
  // 2. Обработка Bluetooth команд
  if (btAvailable()) {
    String cmd = btReadLine();
    cmd.trim();
    cmd.toLowerCase();  // Регистронезависимость
    
    if (cmd == "create" || cmd == "scan") {
      digitalWrite(LED_PIN, HIGH);
      btSend("Creating base map...");
      createBaseMap();
      btSend("Base map created!");
      digitalWrite(LED_PIN, LOW);
      
    } else if (cmd == "sendmap") {
      btSend("Sending map data...");
      sendBaseMapSummary(10);
      btSend("Map sent!");
      
    } else if (cmd == "clearmap") {
      clearBaseMap();
      btSend("Map cleared!");
      
    } else if (cmd == "save") {
      // Убрана проверка if() - функция возвращает void
      saveBaseMap();
      btSend("Map saved to memory!");
      
    } else if (cmd == "compare") {
      if (isBaseMapCreated()) {
        digitalWrite(LED_PIN, HIGH);
        btSend("Comparing with base map...");
        bool found = scanAndCompare();
        btSend(found ? "Changes detected!" : "No changes.");
        digitalWrite(LED_PIN, LOW);
      } else {
        btSend("Error: No base map! Use 'create' first.");
      }
      
    } else if (cmd == "help") {
      btSend("Commands:");
      btSend("  create/scan - Create base map");
      btSend("  compare - Scan and compare");
      btSend("  sendmap - Send map data");
      btSend("  save - Save map to memory");
      btSend("  clearmap - Clear map");
      
    } else {
      btSend("Unknown command. Type 'help'");
    }
  }
  
  // Небольшая задержка для стабильности
  delay(50);
}
