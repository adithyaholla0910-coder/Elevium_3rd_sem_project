#include "servo.h"


extern TIM_HandleTypeDef htim2;

void Servo_Init(void) {

    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);

    Servo_SetAngle(SERVO_CENTER_ANGLE);
}

void Servo_SetAngle(uint8_t angle) {

    if (angle > 180) {
        angle = 180;
    }

    uint32_t pulse_us = 1000 + ((uint32_t)angle * 1000) / 180;

    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pulse_us);
}
