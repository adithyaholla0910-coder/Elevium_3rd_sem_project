#ifndef INC_L298_MOTOR_H_
#define INC_L298_MOTOR_H_

#include "main.h"
#include <stdint.h>

typedef struct {
    TIM_HandleTypeDef *htim;
    uint32_t pwm_channel;
    uint32_t pwm_max_arr;
    GPIO_TypeDef *dir1_port;
    uint16_t dir1_pin;
    GPIO_TypeDef *dir2_port;
    uint16_t dir2_pin;
} L298_Motor_t;

void L298_Init(L298_Motor_t *motor, TIM_HandleTypeDef *htim, uint32_t pwm_channel,
               uint32_t pwm_max_arr, GPIO_TypeDef *dir1_port, uint16_t dir1_pin,
               GPIO_TypeDef *dir2_port, uint16_t dir2_pin);

void L298_SetSpeed(L298_Motor_t *motor, int16_t speed_permille); // -1000 to +1000
void L298_Brake(L298_Motor_t *motor);
void L298_Coast(L298_Motor_t *motor);

#endif
