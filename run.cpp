#include "run.h"
// Include every .h file
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

void run() {
	uint32_t prevTime = HAL_GetTick();
	float deltaTime = 0;
	
	Controller controller(&huart1);
	ControllerValues controllerValues;

	// Set output for all ESCs to 0
	HAL_Delay(5'000); // Wait for ESCs to initialize
	
	while(true) {
		// Calculate delta time
		deltaTime = (HAL_GetTick() - prevTime) / 1000.0f;// ms to seconds
		prevTime = HAL_GetTick();

		// Get raw and filtered gyro data

		// Get controller data
		controllerValues = controller.getValues();

		// 
	}
}

int _write(int file, char *ptr, int len) {
	CDC_Transmit_FS((uint8_t*)ptr, len);
	return len;
}

#ifdef __cplusplus
}
#endif