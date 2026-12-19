#include "./pid.h"

// Private --------------------------------------------------------------------
float PID::clamp_(float input, float min, float max) {
	if (input > max) return max;
	if (input < min) return min;
	return input;
}

// Public ---------------------------------------------------------------------
float PID::compute(float deltaTime, float measurement, float dMeasurement, float setPoint) {
	constexpr float integralLimit = 0.3;
	
	float error = setPoint - measurement;

	float proportional = pids_.p * error;
	
	integral_ += pids_.i * error * deltaTime;
	integral_ = clamp_(integral_, -integralLimit, integralLimit);
	
	float derivative = -pids_.d * ((dMeasurement - prevDMeasurement_) / deltaTime);
	prevDMeasurement_ = dMeasurement;

	return clamp_(proportional + integral_ + derivative, -1, 1);
}
