#include "bluetooth_control.h"

#define BT_SERIAL Serial // Если HC-05 подключён к Serial

void bluetooth_init() {
    BT_SERIAL.begin(9600);
}

void bluetooth_send(String msg) {
    BT_SERIAL.println(msg);
}

bool bluetooth_available() {
    return BT_SERIAL.available();
}

char bluetooth_read() {
    return BT_SERIAL.read();
}
