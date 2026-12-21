#include "./imu.h"
#include <cstdint>

// Constructor ----------------------------------------------------------------
IMU::IMU(I2C_HandleTypeDef hi2c) {
	hi2c_ = hi2c;

	constexpr uint8_t commandAddress = 0x7E;

	// Set Gyro to normal mode
	uint8_t gyroNormalMode = 0x15;
	HAL_I2C_Mem_Write(&hi2c_, i2cAddress_, commandAddress, I2C_MEMADD_SIZE_8BIT, &gyroNormalMode, 1, HAL_MAX_DELAY);
	HAL_Delay(100);
	
	// Set Gyro range to +/- 2000 degrees per sec
	constexpr uint8_t gyroRangeAddress = 0x43;
	uint8_t gyro2000Range = 0x00;
	HAL_I2C_Mem_Write(&hi2c_, i2cAddress_, gyroRangeAddress, I2C_MEMADD_SIZE_8BIT, &gyro2000Range, 1, HAL_MAX_DELAY);

	// Configure FOC (Fast offset compensation) for calibration
	constexpr uint8_t focConfigAddress = 0x69;
	uint8_t focGyroEnable = 0x40;
	HAL_I2C_Mem_Write(&hi2c_, i2cAddress_, focConfigAddress, I2C_MEMADD_SIZE_8BIT, &focGyroEnable, 1, HAL_MAX_DELAY);
	
	// Start the FOC
	uint8_t startFOC = 0x03;
	HAL_I2C_Mem_Write(&hi2c_, i2cAddress_, commandAddress, I2C_MEMADD_SIZE_8BIT, &startFOC, 1, HAL_MAX_DELAY);
	
	// Wait for calibration
	constexpr uint8_t statusAddress = 0x1B;
	uint8_t status;
	constexpr uint8_t focReadyFlag = 0x08;
	do {
		HAL_I2C_Mem_Read(&hi2c_, i2cAddress_, statusAddress, I2C_MEMADD_SIZE_8BIT, &status, 1, HAL_MAX_DELAY);
		HAL_Delay(100);
	} while (!(status & focReadyFlag));

	// Enable the calibration
	constexpr uint8_t offset6Address = 0x77;
	uint8_t offset6Register;
	HAL_I2C_Mem_Read(&hi2c_, i2cAddress_, offset6Address, I2C_MEMADD_SIZE_8BIT, &offset6Register, 1, HAL_MAX_DELAY);
	offset6Register |= 0x80; // gyro offset enable
	HAL_I2C_Mem_Write(&hi2c_, i2cAddress_, offset6Address, I2C_MEMADD_SIZE_8BIT, &offset6Register, 1, HAL_MAX_DELAY);
}

// Public ---------------------------------------------------------------------
RotationRates IMU::getRotationRates() {
	RotationRates rotationRates;
	
	// Get raw data
	constexpr uint8_t gyroAddress = 0x0C;
	uint8_t buffer[6];
	if (HAL_I2C_Mem_Read(&hi2c_, i2cAddress_, gyroAddress, I2C_MEMADD_SIZE_8BIT, buffer, 6, HAL_MAX_DELAY) != HAL_OK) return rotationRates;
	int16_t rollData = combineBytes_(buffer[0], buffer[1]);
	int16_t pitchData = combineBytes_(buffer[2], buffer[3]);
	int16_t yawData = combineBytes_(buffer[4], buffer[5]);
	
	// Convert raw data to degrees/sec
	constexpr float lsbToDegreesPerSec = 16.4; // 1 gyro LSB = 1/16.4 degrees/sec
	rotationRates.roll = rollData / lsbToDegreesPerSec;
	rotationRates.pitch = pitchData / lsbToDegreesPerSec;
	rotationRates.yaw = yawData / lsbToDegreesPerSec;

	rotationRates.isValid = true;
	return rotationRates;
}
