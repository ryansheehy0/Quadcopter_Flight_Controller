#pragma once

#include "./imu.h"

class LowPassFilter {
	private:
		float prevFilteredValue_ = 0;
		float cutoffPeriod_;
		
		float filter_(float value, float deltaTime);
	public:
		LowPassFilter(float cutoffFrequency); // In Hz

		RotationRates filterRotationRates(RotationRates rates, float deltaTime);
};
