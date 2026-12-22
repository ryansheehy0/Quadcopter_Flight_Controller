#pragma once

#include "stm32f4xx_hal.h"
#include "usbd_cdc_if.h"
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

extern I2C_HandleTypeDef hi2c1;

void run();
int _write(int file, char *ptr, int len);

#ifdef __cplusplus
}
#endif