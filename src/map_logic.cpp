#include "map_logic.h"
#include "servo.h"
#include "ultrasonic.h"
#include "bluetooth_control.h"

#define ANGLES 180
float staticMap[ANGLES];
float liveMap[ANGLES];

void map_clear() {
    for (int i = 0; i < ANGLES; i++) staticMap[i] = 0;
}

void map_create() {
    bluetooth_send("Создание карты...");
    for (int a = 0; a < ANGLES; a++) {
        servo_move(a);
        delay(25);
        float d = ultrasonic_scan();
        staticMap[a] = d;
    }
    bluetooth_send("Карта создана.");
}

void map_send() {
    bluetooth_send("Передача карты...");
    for (int i = 0; i < ANGLES; i++) {
        bluetooth_send(String(i) + ":" + String(staticMap[i]));
    }
    bluetooth_send("Передача завершена.");
}

void map_load() {
    bluetooth_send("Загрузка старой карты (пока фиктивно).");
}

void map_update_live() {
    for (int a = 0; a < ANGLES; a += 5) {
        servo_move(a);
        delay(25);
        float d = ultrasonic_scan();
        liveMap[a] = d;
        float diff = staticMap[a] - d;

        if (diff > 10 && diff < 200) { // если объект ближе, чем стена
            bluetooth_send("Движение! угол: " + String(a) + " Δ=" + String(diff) + "см");
        }
    }
}
