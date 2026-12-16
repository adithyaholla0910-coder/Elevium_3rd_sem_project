#ifndef HC05_H
#define HC05_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

typedef enum {
    CAR_STOP = 0,
    CAR_FORWARD,
    CAR_BACKWARD
} CarDirection_t;

typedef struct {
    CarDirection_t direction;
    uint8_t speed_percent;
    uint8_t steering_angle;
} CarControl_t;

void HC05_Init(void);
void HC05_ProcessByte(uint8_t byte);
CarControl_t HC05_GetControlState(void);

#endif
