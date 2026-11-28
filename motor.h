#pragma once

#include "stm32f4xx_hal.h"
#include <stdint.h>

class Motor {
	private:
		TIM_HandleTypeDef* pwm_;
		uint32_t channel_;
		
	public:
		Motor(TIM_HandleTypeDef* pwm, uint32_t channel);
		
		void setOutput(float value); // value is clamped from 0 to 1
};
