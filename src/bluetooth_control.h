#ifndef BLUETOOTH_CONTROL_H
#define BLUETOOTH_CONTROL_H

#include <Arduino.h>

void bluetooth_init();
void bluetooth_send(String msg);
bool bluetooth_available();
char bluetooth_read();

#endif
