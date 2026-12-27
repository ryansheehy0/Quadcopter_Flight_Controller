#include "./lowPassFilter.h"
#include "imu.h"

// Constructor ----------------------------------------------------------------
LowPassFilter::LowPassFilter(float cutoffFrequency) {
	cutoffPeriod_ = 1.0f / (2 * 3.14159 * cutoffFrequency);
}

float LowPassFilter::filter_(float value, float deltaTime) {
	float coefficient = deltaTime / (deltaTime + cutoffPeriod_);
	float filteredValue = prevFilteredValue_ + coefficient * (value - prevFilteredValue_);
	prevFilteredValue_ = filteredValue;
	return filteredValue;
}

// Public ---------------------------------------------------------------------
RotationRates LowPassFilter::filterRotationRates(RotationRates rates, float deltaTime) {
	RotationRates filteredRates;
	filteredRates.pitch = filter_(rates.pitch, deltaTime);
	filteredRates.roll = filter_(rates.roll, deltaTime);
	filteredRates.yaw = filter_(rates.yaw, deltaTime);
	return filteredRates;
}