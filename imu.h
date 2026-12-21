#pragma once

#include "stm32f4xx_hal.h"
#include <stdint.h>

struct Angles {
	float pitch = 0;
	float roll = 0;
	float yaw = 0;
};

struct RotationRates { // deg/sec
	float pitch = 0;
	float roll = 0;
	float yaw = 0;
};

struct RawData {
	int16_t data1;
	int16_t data2;
	int16_t data3;
};

// Part: BMI160
// Data sheet: https://www.mouser.com/datasheet/2/783/BST-BMI160-DS000-1509569.pdf

class IMU {
	private:
		static constexpr uint8_t i2cAddress_ = 0x68 << 1;  
		I2C_HandleTypeDef hi2c_;

		Angles gyroAngleEstimation_;

		float toDegrees_(float radians) { return radians * (180 / 3.14159); }
		int16_t combineBytes_(uint8_t lsb, uint8_t msb) const { return (int16_t(msb) << 8) | lsb; }
		RawData getRawData_(uint8_t reg);
		
	public:
		IMU(I2C_HandleTypeDef hi2c);
	
		RotationRates getRotationRates();
		Angles getAngles() { return gyroAngleEstimation_; } // Drifts over time
};
