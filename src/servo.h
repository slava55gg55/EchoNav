#ifndef SERVO_H
#define SERVO_H

#include <Arduino.h>

void servo_init();
void servo_move(int angle);
void servo_sweep_step(int from, int to, int step);
int servo_get_angle();

#endif
