#include "../motor.h"

extern "C" void Error_Handler(void);

// Constructor -----------------------------------------------------------------
Motor::Motor(TIM_HandleTypeDef* pwm, uint32_t channel) {
	pwm_ = pwm;
	channel_ = channel;
	
	__HAL_TIM_SET_COMPARE(pwm, channel, 1'000); // Start with 0 motor output
	
	if (HAL_TIM_PWM_Start(pwm, channel) != HAL_OK) {
		Error_Handler();
	}
}

// Public ----------------------------------------------------------------------
void Motor::setOutput(float value) {
	// Clamp value from 0 to 1
	if (value < 0) value = 0;
	if (value > 1) value = 1;

	uint32_t pwmValue = (value * 1'000) + 1'000; // Convert to 1'000 to 2'000

	// Set motor output
	__HAL_TIM_SET_COMPARE(pwm_, channel_, pwmValue);
}
