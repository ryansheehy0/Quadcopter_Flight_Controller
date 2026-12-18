#pragma once

#include "stm32f4xx_hal.h"
#include <stdint.h>

struct ControllerValues {
	bool isValid;
	// Normalized from 0 to 1
	float throttle;
	float leftPot;
	float rightPot;
	// In degrees/sec
	float pitch;
	float roll;
	float yaw;
};

struct Rates {
	float pitch;
	float roll;
	float yaw;
};

// NOTE: The code knows the controller has disconnected if the left and right pots are both set to 0.

class Controller {
	private:
		UART_HandleTypeDef* uart_;
		
		Rates maxRates_;
		Rates centerSensitivity_;
		Rates expo_;
		float maxThrottle_;

		uint16_t combineBytes_(uint8_t lsb, uint8_t msb) const { return (uint16_t(msb) << 8) | lsb; }
		
		float actualRatesEquation_(
			float input, // -1 to 1
			float maxRate, // deg/sec
			float centerSensitivity, // deg/sec
		 	float expo // 0 to 1
		);
		
	public: 
		Controller (UART_HandleTypeDef* uart);

		ControllerValues getValues();
};