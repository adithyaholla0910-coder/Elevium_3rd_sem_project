#include "hc05.h"

extern UART_HandleTypeDef huart1;
static uint8_t rx_byte;

static volatile CarControl_t car_state = {
    .direction = CAR_STOP,
    .speed_percent = 50,
    .steering_angle = 90
};

void HC05_Init(void){
    HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
}

void HC05_ProcessByte(uint8_t byte) {
    switch (byte) {
        case 'F':
            car_state.direction = CAR_FORWARD;
            car_state.steering_angle = 90;
            break;
        case 'B':
            car_state.direction = CAR_BACKWARD;
            car_state.steering_angle = 90;
            break;
        case 'L':
            car_state.steering_angle = 45;
            break;
        case 'R':
            car_state.steering_angle = 135;
            break;
        case 'G':
            car_state.direction = CAR_FORWARD;
            car_state.steering_angle = 45;
            break;
        case 'I':
            car_state.direction = CAR_FORWARD;
            car_state.steering_angle = 135;
            break;
        case 'H':
            car_state.direction = CAR_BACKWARD;
            car_state.steering_angle = 45;
            break;
        case 'J':
            car_state.direction = CAR_BACKWARD;
            car_state.steering_angle = 135;
            break;
        case 'S':
            car_state.direction = CAR_STOP;
            car_state.steering_angle = 90;
            break;
        case '0' ... '9':
            car_state.speed_percent = (byte - '0') * 10;
            break;
        case 'q':
            car_state.speed_percent = 100;
            break;
        default:
            break;
    }
}

CarControl_t HC05_GetControlState(void) {
    return car_state;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART1) {
        HC05_ProcessByte(rx_byte);
        HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
    }
}
