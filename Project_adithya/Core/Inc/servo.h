#ifndef SERVO_H
#define SERVO_H

#include "main.h"
#include <stdint.h>


#define SERVO_LEFT_ANGLE    45
#define SERVO_CENTER_ANGLE  90
#define SERVO_RIGHT_ANGLE   135

void Servo_Init(void);
void Servo_SetAngle(uint8_t angle);

#endif
