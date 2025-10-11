#include <Arduino.h>
#include <ESP32Servo.h>
#include "servo.h"
#include "ultrasonic.h"
#include "map_logic.h"
#include "bluetooth_control.h"
#include "button_control.h"

// Пины
#define SERVO_SCAN_PIN 15
#define SERVO_ROTATE_PIN 13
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
  rotateServo.write(90);
}

// Вспомогательная функция мигания LED
void blinkLED(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  
  // LED инициализация
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  // Bluetooth инициализация
  bluetoothInit(BT_RX_PIN, BT_TX_PIN, 9600);
  btSend("System booting...");
  
  // Кнопка
  buttonInit(BUTTON_PIN);
  
  // Серво для сканирования
  servoInit(SERVO_SCAN_PIN);
  
  // Серво для поворота корпуса
  rotateServo.attach(SERVO_ROTATE_PIN);
  rotateServo.write(90);
  
  // Инициализация карты
  mapInit(SERVO_SCAN_PIN, TRIG_PIN, ECHO_PIN);
  setRotateCallback(rotateFunction);
  
  // Попытка загрузить карту из памяти
  if (loadBaseMap()) {
    btSend("Loaded base map from memory.");
    blinkLED(2);
  } else {
    btSend("No saved map. Use 'create' command.");
    blinkLED(1);
  }
  
  btSend("Ready. Commands: create, scan, compare, sendmap, save, clearmap, help");
}

void loop() {
  // 1. Обработка кнопки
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
    cmd.toLowerCase();
    
    if (cmd == "create" || cmd == "scan") {
      digitalWrite(LED_PIN, HIGH);
      btSend("Creating base map...");
      createBaseMap();
      btSend("Base map created!");
      digitalWrite(LED_PIN, LOW);
      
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
      
    } else if (cmd == "sendmap") {
      if (isBaseMapCreated()) {
        btSend("Sending map data...");
        sendBaseMapSummary(10);
        btSend("Map sent!");
      } else {
        btSend("Error: No base map created.");
      }
      
    } else if (cmd == "save") {
      if (isBaseMapCreated()) {
        saveBaseMap();
        btSend("Map saved to memory!");
      } else {
        btSend("Error: No base map to save.");
      }
      
    } else if (cmd == "clearmap") {
      clearBaseMap();
      btSend("Map cleared!");
      
    } else if (cmd == "help") {
      btSend("Commands:");
      btSend("  create/scan - Create base map");
      btSend("  compare - Scan and compare");
      btSend("  sendmap - Send map data");
      btSend("  save - Save map to memory");
      btSend("  clearmap - Clear map");
      
    } else if (cmd.length() > 0) {
      btSend("Unknown command. Type 'help'");
    }
  }
  
  delay(50);
}
