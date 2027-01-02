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
	// Initialize
	uint32_t previousTime = __HAL_TIM_GET_COUNTER(&htim3); 
	uint32_t currentTime;
	float deltaTime = 0;
	
	Controller controller(&huart1);
	ControllerValues controllerValues;
	
	IMU imu(&hi2c1);
	RotationRates rawGyroRates;
	GyroLowPassFilter firstFilter(120);
	GyroLowPassFilter secondFilter(80);
	RotationRates filtered;
	RotationRates dFiltered;

	PIDValues pitchAndRollPIDs;
	pitchAndRollPIDs.p = 0.002;
	pitchAndRollPIDs.i = 0.001;
	pitchAndRollPIDs.d = 0.0005;
	PIDValues yawPIDs;
	yawPIDs.p = 0.003;
	yawPIDs.i = 0.001;
	yawPIDs.d = 0.0;
	PID pitchPID(pitchAndRollPIDs);
	PID rollPID(pitchAndRollPIDs);
	PID yawPID(yawPIDs);

	float pitch;
	float roll;
	float yaw;
	
	ESC frontLeft(&htim2, TIM_CHANNEL_1);
	ESC backLeft(&htim2, TIM_CHANNEL_2);
	ESC backRight(&htim2, TIM_CHANNEL_3);
	ESC frontRight(&htim2, TIM_CHANNEL_4);

	// Wait 5 seconds for ESCs to initialize
	HAL_Delay(5'000);
	
	// Set motor output to 0
	frontLeft.setOutput(0);
	backLeft.setOutput(0);
	backRight.setOutput(0);
	frontRight.setOutput(0);
	
	// Check if throttle is 0
	do {
		controllerValues = controller.getValues();
		if (!controllerValues.isValid) continue;
	} while(controllerValues.throttle > 0.01);

	// Beep motors (Not available with my ESCs)

	while(true) {
		// Calculate delta time
		currentTime = __HAL_TIM_GET_COUNTER(&htim3);
		deltaTime = (currentTime - previousTime) / 1'000'000.0f; // micro to sec
		previousTime = currentTime;
		
		// Read controller data
		controllerValues = controller.getValues();

		// Get raw rotation rates from gyro
		rawGyroRates = imu.getRotationRates();

		// If controller or IMU disconnects, set all motors to 0 and continue
		if (!controllerValues.isValid || !rawGyroRates.isValid) {
			frontLeft.setOutput(0);
			backLeft.setOutput(0);
			backRight.setOutput(0);
			frontRight.setOutput(0);
			continue;
		}
		
		// Filter rotation rates
		filtered = firstFilter.filter(rawGyroRates, deltaTime);
		dFiltered = secondFilter.filter(filtered, deltaTime);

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
		yaw = yawPID.compute(
			deltaTime,
			filtered.yaw,
			dFiltered.yaw,
			controllerValues.yaw
		);

		// Motor mixing
		frontLeft.setOutput(controllerValues.throttle + roll - pitch + yaw);
		backLeft.setOutput(controllerValues.throttle + roll + pitch - yaw);
		backRight.setOutput(controllerValues.throttle - roll + pitch + yaw);
		frontRight.setOutput(controllerValues.throttle - roll - pitch - yaw);
	}
}

#ifdef __cplusplus
}
#endif