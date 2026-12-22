#include "./run.h"
#include "../../imu.h"
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

struct Angles {
	float pitch = 0;
	float roll = 0;
	float yaw = 0;
};

void run() {
	IMU imu(&hi2c1);
	RotationRates rotationRates;
	Angles angles;

	uint32_t prevTime = HAL_GetTick();
	float deltaTime = 0;
	float printTime = 0;
	
	while(true) {
		deltaTime = (HAL_GetTick() - prevTime) / 1000.0f;// ms to seconds
		prevTime = HAL_GetTick();
		printTime += deltaTime;
		
		rotationRates = imu.getRotationRates();
		if (!rotationRates.isValid) {
			printf("IMU not valid.\r\n");
			return;
		}

		angles.pitch += rotationRates.pitch * deltaTime; 
		angles.roll += rotationRates.roll * deltaTime;
		angles.yaw += rotationRates.yaw * deltaTime;
		
		// Print every second
		if (printTime > 1) {
			printf("Pitch:%f Roll:%f Yaw:%f\r\n",
				angles.pitch,
				angles.roll,
				angles.yaw
			);
			printTime = 0;
		}
	}
}

int _write(int file, char *ptr, int len) {
	CDC_Transmit_FS((uint8_t*)ptr, len);
	return len;
}

#ifdef __cplusplus
}
#endif