#include "map_logic.h"
#include "ultrasonic.h"
#include "bluetooth_control.h"
#include "servo.h"
#include <Preferences.h>

#define MAP_DEGREE_COUNT 180

static uint16_t baseMap[MAP_DEGREE_COUNT];
static uint16_t liveMap[MAP_DEGREE_COUNT];
static bool baseMapCreated = false;
static void (*rotateCallback)(int) = nullptr;
static uint8_t scanServoPinLocal = 255;
static const char *PREF_NS = "robot_map_v1";

void mapInit(uint8_t scanServoPin, uint8_t trigPin, uint8_t echoPin) {
  scanServoPinLocal = scanServoPin;
  ultrasonicInit(trigPin, echoPin);
  
  // Инициализация массивов
  for (int i = 0; i < MAP_DEGREE_COUNT; i++) {
    baseMap[i] = 400;
    liveMap[i] = 400;
  }
}

void createBaseMap(uint8_t stepDeg, uint16_t delayMsPerStep) {
  if (stepDeg == 0) stepDeg = 2;
  
  btSend("map: creating base map...");
  
  for (int a = 0; a < MAP_DEGREE_COUNT; a += stepDeg) {
    setServoAngle(a);
    delay(delayMsPerStep);
    long d = ultrasonicScan();
    baseMap[a] = (uint16_t)d;
    
    // Интерполяция для промежуточных углов
    if (a > 0 && stepDeg > 1) {
      for (int j = 1; j < stepDeg && (a - j) >= 0; j++) {
        baseMap[a - j] = baseMap[a - stepDeg] + 
          ((baseMap[a] - baseMap[a - stepDeg]) * j) / stepDeg;
      }
    }
  }
  
  baseMapCreated = true;
  btSend("map: base map created.");
}

bool loadBaseMap() {
  Preferences prefs;
  if (!prefs.begin(PREF_NS, true)) {
    Serial.println("Failed to open Preferences");
    return false;
  }
  
  if (!prefs.isKey("has_map")) {
    prefs.end();
    return false;
  }
  
  size_t needed = sizeof(baseMap);
  size_t bytesRead = prefs.getBytes("base", (void*)baseMap, needed);
  prefs.end();
  
  if (bytesRead != needed) {
    Serial.println("Failed to read map data");
    return false;
  }
  
  baseMapCreated = true;
  btSend("map: loaded from storage.");
  return true;
}

void saveBaseMap() {
  if (!baseMapCreated) {
    btSend("map: nothing to save.");
    return;
  }
  
  Preferences prefs;
  if (!prefs.begin(PREF_NS, false)) {
    btSend("map: save failed (storage error).");
    return;
  }
  
  prefs.putBool("has_map", true);
  prefs.putBytes("base", (const void*)baseMap, sizeof(baseMap));
  prefs.end();
  
  btSend("map: saved to storage.");
}

void clearBaseMap() {
  Preferences prefs;
  if (!prefs.begin(PREF_NS, false)) return;
  
  prefs.remove("base");
  prefs.putBool("has_map", false);
  prefs.end();
  
  // Очистка массива
  for (int i = 0; i < MAP_DEGREE_COUNT; i++) {
    baseMap[i] = 400;
  }
  
  baseMapCreated = false;
  btSend("map: cleared.");
}

bool scanAndCompare(uint8_t stepDeg, uint16_t delayMsPerStep) {
  if (!baseMapCreated) {
    btSend("map: no base map for comparison.");
    return false;
  }
  
  if (stepDeg == 0) stepDeg = 2;
  
  int minDist = 9999;
  int personAngle = -1;
  
  for (int a = 0; a < MAP_DEGREE_COUNT; a += stepDeg) {
    setServoAngle(a);
    delay(delayMsPerStep);
    long d = ultrasonicScan();
    liveMap[a] = (uint16_t)d;
    
    int diff = (int)baseMap[a] - (int)liveMap[a];
    
    // Порог: объект на 15+ см ближе базы, но не ближе 5 см
    if (diff > 15 && liveMap[a] > 5 && liveMap[a] < 300) {
      if (liveMap[a] < minDist) {
        minDist = liveMap[a];
        personAngle = a;
      }
    }
  }
  
  if (personAngle != -1) {
    String msg = "person at angle " + String(personAngle) + 
                 " dist " + String(minDist) + "cm";
    btSend(msg);
    
    if (rotateCallback) rotateCallback(personAngle);
    return true;
  }
  
  return false;
}

void sendBaseMapSummary(uint8_t sampleStep) {
  if (!baseMapCreated) {
    btSend("map: no data to send.");
    return;
  }
  
  if (sampleStep == 0) sampleStep = 10;
  
  btSend("=== BASE MAP ===");
  for (int i = 0; i < MAP_DEGREE_COUNT; i += sampleStep) {
    String line = String(i) + "deg:" + String(baseMap[i]) + "cm";
    btSend(line);
    delay(10); // Задержка для стабильности BT
  }
  btSend("=== END MAP ===");
}

void setRotateCallback(void (*rotateFn)(int angle)) {
  rotateCallback = rotateFn;
}

bool isBaseMapCreated() {
  return baseMapCreated;
}
