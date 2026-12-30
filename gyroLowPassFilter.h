#pragma once

#include "./imu.h"

class GyroLowPassFilter {
	private:
		RotationRates prevFilteredValues_;
		float cutoffPeriod_;
		
	public:
		GyroLowPassFilter(float cutoffFrequencyHz);

		RotationRates filter(RotationRates rates, float deltaTime);
};
