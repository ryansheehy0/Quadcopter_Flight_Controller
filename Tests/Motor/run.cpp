#include "run.h"
#include "../../motor.h"
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

void run() {
	Motor motor(&htim2, TIM_CHANNEL_1);
	
	int seconds = 5;
	int divisions = 5;
	constexpr float max = 0.5f;
	float output = 0;

	// Linear ramp up
	for (int i = 0; i < divisions; i++) {
		output += max / divisions;
		if (output > max) output = max;
		motor.setOutput(output);
		HAL_Delay((seconds * 1'000) / divisions);
	}

	// Ramp down
	motor.setOutput(max / 2);
	HAL_Delay(1'000);
	motor.setOutput(0);
}

#ifdef __cplusplus
}
#endif
