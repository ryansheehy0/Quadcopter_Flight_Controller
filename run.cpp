#include "./run.h"
#include "./controller.h"
#include "./esc.h"
#include "./gyroLowPassFilter.h"
#include "./imu.h"
#include "./pid.h"
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

void run() {
	uint32_t previousTime = __HAL_TIM_GET_COUNTER(&htim5); 
	uint32_t currentTime;
	float deltaTime = 0;
	
	Controller controller(&huart1);
	ControllerValues controllerValues;
	
	ESC frontLeft(&htim1, TIM_CHANNEL_1);
	ESC backLeft(&htim2, TIM_CHANNEL_1);
	ESC backRight(&htim3, TIM_CHANNEL_1);
	ESC frontRight(&htim4, TIM_CHANNEL_1);

	IMU imu(&hi2c1);
	RotationRates rawGyroData;
	GyroLowPassFilter piFilter(120);
	GyroLowPassFilter dFilter(80);
	RotationRates piFiltered;
	RotationRates dFiltered;

	PIDValues pitchAndRollPIDs;
		pitchAndRollPIDs.p = 0.002;
		pitchAndRollPIDs.i = 0.001;
		pitchAndRollPIDs.d = 0.0005;
	PID pitchPID(pitchAndRollPIDs);
	PID rollPID(pitchAndRollPIDs);
	PIDValues yawPIDs;
		yawPIDs.p = 0.003;
		yawPIDs.i = 0.001;
		yawPIDs.d = 0.0;
	PID yawPID(yawPIDs);

	float pitch;
	float roll;
	float yaw;

	// Wait 5 seconds for ESCs to initialize
	HAL_Delay(5'000);
	
	// Set output for all ESCs to 0
	frontLeft.setOutput(0);
	backLeft.setOutput(0);
	backRight.setOutput(0);
	frontRight.setOutput(0);
	
	// Check if throttle is 0
	do {
		controllerValues = controller.getValues();
		if (!controllerValues.isValid) continue;
	} while(controllerValues.throttle != 0);

	// Beep motors
	
	while(true) {
		// Calculate delta time
		currentTime = __HAL_TIM_GET_COUNTER(&htim5);
		deltaTime = (currentTime - previousTime) / 1'000'000.0f; // micro-seconds to seconds
		previousTime = currentTime;

		// Get raw rotation rates from gyro
		rawGyroData = imu.getRotationRates();

		// Filter rotation rates
		piFiltered = piFilter.filter(rawGyroData, deltaTime);
		dFiltered = dFilter.filter(piFiltered, deltaTime);
		
		// Read controller data
		controllerValues = controller.getValues();

		// If controller data or gyro data isn't valid for 1.5sec, set all motors to 0 and continue.

		// PID: Controller as set point and filtered as measured
		pitch = pitchPID.compute(
			deltaTime,
			piFiltered.pitch,
			dFiltered.pitch,
			controllerValues.pitch
		);
		roll = rollPID.compute(
			deltaTime,
			piFiltered.roll,
			dFiltered.roll,
			controllerValues.roll
		);
		yaw = rollPID.compute(
			deltaTime,
			piFiltered.yaw,
			dFiltered.yaw,
			controllerValues.yaw
		);

		// Motor mixing
		frontLeft.setOutput(controllerValues.throttle - roll - pitch - yaw);
		backLeft.setOutput(controllerValues.throttle - roll + pitch + yaw);
		backRight.setOutput(controllerValues.throttle + roll + pitch - yaw);
		frontRight.setOutput(controllerValues.throttle + roll - pitch + yaw);
	}
}

int _write(int file, char *ptr, int len) {
	CDC_Transmit_FS((uint8_t*)ptr, len);
	return len;
}

#ifdef __cplusplus
}
#endif