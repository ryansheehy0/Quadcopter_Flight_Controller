#pragma once

struct PIDValues {
	float p;
	float i;
	float d;
};

class PID {
	private:
		PIDValues pids_;
		float integral_ = 0;
		float prevDMeasurement_ = 0;

		float clamp_(float input, float min, float max);
		
	public:
		PID(PIDValues pids) {pids_ = pids;}

		float compute(float deltaTime, float measuredData, float filteredData, float setPoint);
};