#pragma once

class LowPassFilter {
	private:
		float prevFilteredValue_ = 0;
		float cutoffPeriod_;
		
	public:
		LowPassFilter(float cutoffFrequency);
		
		float filter(float value, float deltaTime);
};
