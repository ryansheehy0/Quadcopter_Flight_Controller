#include "stm32f4xx_hal.h"
#include "usbd_cdc_if.h"
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

extern TIM_HandleTypeDef htim5; // deltaTime
extern UART_HandleTypeDef huart1; // Controller
extern TIM_HandleTypeDef htim1; // frontLeft
extern TIM_HandleTypeDef htim2; // backLeft
extern TIM_HandleTypeDef htim3; // backRight
extern TIM_HandleTypeDef htim4; // frontRight
extern I2C_HandleTypeDef hi2c1; // IMU

void run();
int _write(int file, char *ptr, int len);

#ifdef __cplusplus
}
#endif