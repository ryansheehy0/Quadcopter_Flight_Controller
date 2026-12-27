#include "run.h"
#include "./controller.h"
#include "./esc.h"
#include "./imu.h"
#include "./lowPassFilter.h"
#include "./pid.h"
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

void run() {
	uint32_t prevTime = HAL_GetTick();
	float deltaTime = 0;
	
	Controller controller(&huart1);
	ControllerValues controllerValues;
	
	ESC topLeft(&htim0, TIM_CHANNEL_1);
	ESC bottomLeft(&htim1, TIM_CHANNEL_1);
	ESC bottomRight(&htim2, TIM_CHANNEL_1);
	ESC topRight(&htim3, TIM_CHANNEL_1);

	IMU imu(&hi2c1);
	RotationRates gyro;
	LowPassFilter filter(120);
	LowPassFilter dFilter(50);
	RotationRates filtered;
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
	topLeft.setOutput(0); // frontLeft
	bottomLeft.setOutput(0); // backLeft
	bottomRight.setOutput(0); // backRight
	topRight.setOutput(0); // frontRight
	
	// Check of throttle is 0
	do {
		controllerValues = controller.getValues();
		if (controllerValues.isValid) continue;
	} while(controllerValues.throttle == 0);

	// Beep motors
	
	while(true) {
		// Calculate delta time
		deltaTime = (HAL_GetTick() - prevTime) / 1000.0f;// ms to seconds
		prevTime = HAL_GetTick();

		// Get raw rotation rates from gyro
		gyro = imu.getRotationRates();

		// Filter rotation rates
		filtered = filter.filterRotationRates(gyro, deltaTime);
		dFiltered = dFilter.filterRotationRates(filtered, deltaTime);
		
		// Read controller data
		controllerValues = controller.getValues();

		// If controller data or gyro data isn't valid for 1.5sec, set all motors to 0 and continue.

		// PID: Controller as set point and filtered as measured
		pitch = pitchPID.compute(
			deltaTime,
		 	filtered.pitch,
			dFiltered.pitch,
			controllerValues.pitch
		);
		roll = rollPID.compute(
			deltaTime,
			filtered.roll,
			dFiltered.roll,
			controllerValues.roll
		);
		yaw = rollPID.compute(
			deltaTime,
			filtered.yaw,
			dFiltered.yaw,
			controllerValues.yaw
		);

		// Motor mixing
		topLeft.setOutput(    controllerValues.throttle - roll - pitch - yaw);
		bottomLeft.setOutput( controllerValues.throttle - roll + pitch + yaw);
		bottomRight.setOutput(controllerValues.throttle + roll + pitch - yaw);
		topRight.setOutput(   controllerValues.throttle + roll - pitch + yaw);
	}
}

int _write(int file, char *ptr, int len) {
	CDC_Transmit_FS((uint8_t*)ptr, len);
	return len;
}

#ifdef __cplusplus
}
#endif