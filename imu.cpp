#include "./imu.h"

// Constructor ----------------------------------------------------------------
IMU::IMU(I2C_HandleTypeDef hi2c) {
	hi2c_ = hi2c;

	// Addresses
	constexpr uint8_t commandAddress = 0x7E;
	uint8_t gyroNormalMode = 0x15;
	constexpr uint8_t gyroRangeAddress = 0x43;
	uint8_t gyro2000Resolution = 0x00;
	constexpr uint8_t focAddress = 0x69; // Fast offset compensation (Used for calibration)
	uint8_t startFOC = ;
	

	// Set Gyro to normal mode
	HAL_I2C_Mem_Write(&hi2c, i2cAddress_, commandAddress, I2C_MEMADD_SIZE_8BIT, &gyroNormalMode, 1, HAL_MAX_DELAY);
	// Set Gyro range to +/- 2000 degrees per sec
	HAL_I2C_Mem_Write(&hi2c, i2cAddress_, gyroRangeAddress, I2C_MEMADD_SIZE_8BIT, &gyro2000Resolution, 1, HAL_MAX_DELAY);

	// Configure FOC
	HAL_I2C_Mem_Write(&hi2c, i2cAddress_, focAddress, I2C_MEMADD_SIZE_8BIT, &, 1, HAL_MAX_DELAY);
	// Calibrate gyroscope
	HAL_I2C_Mem_Write(&hi2c, i2cAddress_, commandAddress, I2C_MEMADD_SIZE_8BIT, &startFOC, 1, HAL_MAX_DELAY);
	// 
}

// Private --------------------------------------------------------------------
RawData IMU::getRawData_(uint8_t reg) {
	
}

// Public ---------------------------------------------------------------------
RotationRates IMU::getRotationRates() {
	
}
