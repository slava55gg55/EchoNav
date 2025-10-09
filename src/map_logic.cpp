#include "map_logic.h"
#include "ultrasonic.h"
#include "bluetooth_control.h"
#include "servo.h"        // используем только для сканирования (если в main вы инициализируете сканирующий серво)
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
  // Не вызываем servoInit здесь — пусть main сделает инициализацию серво(ов).
  ultrasonicInit(trigPin, echoPin);
  // Помним: перед сканом нужно убедиться, что серво инициализировано в main.
}

void createBaseMap(uint8_t stepDeg, uint16_t delayMsPerStep) {
  btSend("map: creating base map...");
  // Требуем, чтобы сканирующий серво уже был проинициализирован (в main)
  for (int a = 0; a < MAP_DEGREE_COUNT; a += stepDeg) {
    setServoAngle(a); // используем ваше API
    delay(delayMsPerStep);
    long d = ultrasonicScan();
    baseMap[a] = (uint16_t) d;
  }
  baseMapCreated = true;
  btSend("map: base map created.");
  saveBaseMap();
}

bool loadBaseMap() {
  Preferences prefs;
  if (!prefs.begin(PREF_NS, true)) return false; // read-only begin
  size_t needed = sizeof(baseMap);
  if (!prefs.isKey("has_map")) {
    prefs.end();
    return false;
  }
  // читаем блок
  prefs.getBytes("base", (void*)baseMap, needed);
  prefs.end();
  baseMapCreated = true;
  btSend("map: loaded from storage.");
  return true;
}

void saveBaseMap() {
  Preferences prefs;
  if (!prefs.begin(PREF_NS, false)) return;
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
  baseMapCreated = false;
  btSend("map: cleared.");
}

bool scanAndCompare(uint8_t stepDeg, uint16_t delayMsPerStep) {
  if (!baseMapCreated) return false;
  int minDist = 9999;
  int personAngle = -1;

  for (int a = 0; a < MAP_DEGREE_COUNT; a += stepDeg) {
    setServoAngle(a);
    delay(delayMsPerStep);
    long d = ultrasonicScan();
    liveMap[a] = (uint16_t)d;
    int diff = (int)baseMap[a] - (int)liveMap[a]; // >0 => ближе чем в базе
    if (diff > 10 && diff < 300) { // порог 10 см, исключаем шум и очень близкие ошибки
      if (liveMap[a] < minDist) {
        minDist = liveMap[a];
        personAngle = a;
      }
    }
  }

  if (personAngle != -1) {
    String msg = "person at angle " + String(personAngle) + " dist " + String(minDist) + "cm";
    btSend(msg);
    // вызываем callback поворота корпуса (если задан)
    if (rotateCallback) rotateCallback(personAngle);
    return true;
  }
  return false;
}

void sendBaseMapSummary(uint8_t sampleStep) {
  String out = "base_map: ";
  for (int i = 0; i < MAP_DEGREE_COUNT; i += sampleStep) {
    out += String(i) + ":" + String(baseMap[i]) + " ";
  }
  btSend(out);
}

void setRotateCallback(void (*rotateFn)(int angle)) {
  rotateCallback = rotateFn;
}

bool isBaseMapCreated() {
  return baseMapCreated;
}
