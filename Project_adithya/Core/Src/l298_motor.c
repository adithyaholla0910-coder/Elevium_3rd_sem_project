#include "l298_motor.h"

void L298_Init(L298_Motor_t *motor, TIM_HandleTypeDef *htim, uint32_t pwm_channel,
               uint32_t pwm_max_arr, GPIO_TypeDef *dir1_port, uint16_t dir1_pin,
               GPIO_TypeDef *dir2_port, uint16_t dir2_pin)
{
    motor->htim = htim;
    motor->pwm_channel = pwm_channel;
    motor->pwm_max_arr = pwm_max_arr;
    motor->dir1_port = dir1_port;
    motor->dir1_pin = dir1_pin;
    motor->dir2_port = dir2_port;
    motor->dir2_pin = dir2_pin;

    L298_Coast(motor);
    HAL_TIM_PWM_Start(motor->htim, motor->pwm_channel);
}

void L298_SetSpeed(L298_Motor_t *motor, int16_t speed_permille)
{
    if (speed_permille > 1000) speed_permille = 1000;
    if (speed_permille < -1000) speed_permille = -1000;

    if (speed_permille > 0)
    {
        // Forward: IN1 = 1, IN2 = 0
        HAL_GPIO_WritePin(motor->dir1_port, motor->dir1_pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(motor->dir2_port, motor->dir2_pin, GPIO_PIN_RESET);
        uint32_t ccr = (uint32_t)(((uint64_t)speed_permille * motor->pwm_max_arr) / 1000ULL);
        __HAL_TIM_SET_COMPARE(motor->htim, motor->pwm_channel, ccr);
    }
    else if (speed_permille < 0)
    {
        // Reverse: IN1 = 0, IN2 = 1
        HAL_GPIO_WritePin(motor->dir1_port, motor->dir1_pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(motor->dir2_port, motor->dir2_pin, GPIO_PIN_SET);
        uint64_t mag = (uint64_t)(-speed_permille);
        uint32_t ccr = (uint32_t)((mag * motor->pwm_max_arr) / 1000ULL);
        __HAL_TIM_SET_COMPARE(motor->htim, motor->pwm_channel, ccr);
    }
    else
    {
        L298_Coast(motor);
    }
}

void L298_Brake(L298_Motor_t *motor)
{
    // Electronic brake: both terminals tied high, full PWM enable
    HAL_GPIO_WritePin(motor->dir1_port, motor->dir1_pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(motor->dir2_port, motor->dir2_pin, GPIO_PIN_SET);
    __HAL_TIM_SET_COMPARE(motor->htim, motor->pwm_channel, motor->pwm_max_arr);
}

void L298_Coast(L298_Motor_t *motor)
{
    // Freewheel stop: PWM duty = 0
    HAL_GPIO_WritePin(motor->dir1_port, motor->dir1_pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(motor->dir2_port, motor->dir2_pin, GPIO_PIN_RESET);
    __HAL_TIM_SET_COMPARE(motor->htim, motor->pwm_channel, 0U);
}
