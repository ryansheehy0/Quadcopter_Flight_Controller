#include "stm32f4xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

extern TIM_HandleTypeDef htim3; // deltaTime
extern UART_HandleTypeDef huart1; // Controller
extern I2C_HandleTypeDef hi2c1; // IMU
extern TIM_HandleTypeDef htim2; // ESCs

void run();

#ifdef __cplusplus
}
#endif