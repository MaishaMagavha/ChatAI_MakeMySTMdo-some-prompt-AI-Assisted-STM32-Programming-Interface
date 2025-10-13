/**
 * @file GPIO_PWM_OUTPUT.c
 * @brief Simple wrapper and documentation for PWM output initialization.
 *
 * This file wraps the PWM initialization from hal_timer_pwm.c.
 */

#include "hal_lib.h"

/**
 * @brief Initializes TIM3 Channel 1 for PWM generation on PA6.
 *
 * @param frequency_hz The desired PWM frequency.
 * @param duty_cycle_percent The initial duty cycle (0-100%).
 * @return HAL_StatusTypeDef Status of the initialization.
 */
HAL_StatusTypeDef GPIO_PWM_OUTPUT_Init(uint32_t frequency_hz, uint32_t duty_cycle_percent)
{
    // Functionality provided by HAL_PWM3_Init_Channel1 in hal_timer_pwm.c
    return HAL_PWM3_Init_Channel1(frequency_hz, duty_cycle_percent);
}

/**
 * @brief Sets the duty cycle of the running PWM signal.
 *
 * @param duty_cycle_percent The new duty cycle (0-100%).
 */
void GPIO_PWM_OUTPUT_Set_DutyCycle(uint32_t duty_cycle_percent)
{
    // Functionality provided by HAL_PWM3_Set_DutyCycle in hal_timer_pwm.c
    HAL_PWM3_Set_DutyCycle(duty_cycle_percent);
}
