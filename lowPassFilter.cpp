#include "./lowPassFilter.h"

// Constructor ----------------------------------------------------------------
LowPassFilter::LowPassFilter(float cutoffFrequency) {
	cutoffPeriod_ = 1.0f / (2 * 3.14159 * cutoffFrequency);
}

// Public ---------------------------------------------------------------------
float LowPassFilter::filter(float value, float deltaTime) {
	float coefficient = deltaTime / (deltaTime + cutoffPeriod_);
	float filteredValue = prevFilteredValue_ + coefficient * (value - prevFilteredValue_);
	prevFilteredValue_ = filteredValue;
	return filteredValue;
}
