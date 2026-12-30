#include "./gyroLowPassFilter.h"

// Constructor ----------------------------------------------------------------
GyroLowPassFilter::GyroLowPassFilter(float cutoffFrequencyHz) {
	cutoffPeriod_ = 1.0f / (2 * 3.14159 * cutoffFrequencyHz);
}

// Public ---------------------------------------------------------------------
RotationRates GyroLowPassFilter::filter(RotationRates rates, float deltaTime) {
	RotationRates filteredRates;
	filteredRates.isValid = true;

	float coefficient = deltaTime / (deltaTime + cutoffPeriod_);

	// Calculate filtered rates
	filteredRates.pitch = prevFilteredValues_.pitch + coefficient * (rates.pitch - prevFilteredValues_.pitch);
	filteredRates.roll = prevFilteredValues_.roll + coefficient * (rates.roll - prevFilteredValues_.roll);
	filteredRates.yaw = prevFilteredValues_.yaw + coefficient * (rates.yaw - prevFilteredValues_.yaw);

	// Set previous rates
	prevFilteredValues_ = filteredRates;
	
	return filteredRates;
}