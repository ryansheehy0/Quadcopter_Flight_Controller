#pragma once

#include "stm32f4xx_hal.h"
#include <stdint.h>

struct RotationRates { // deg/sec
	bool isValid = false;
	float pitch = 0;
	float roll = 0;
	float yaw = 0;
};

// Part: BMI160
// Data sheet: https://www.mouser.com/datasheet/2/783/BST-BMI160-DS000-1509569.pdf
// Baud rate: 400'000

class IMU {
	private:
		static constexpr uint8_t i2cAddress_ = 0x68 << 1;  
		I2C_HandleTypeDef* hi2c_;

		int16_t combineBytes_(uint8_t lsb, uint8_t msb) const { return (int16_t(msb) << 8) | lsb; }
		
	public:
		IMU(I2C_HandleTypeDef* hi2c);
	
		RotationRates getRotationRates();
};
