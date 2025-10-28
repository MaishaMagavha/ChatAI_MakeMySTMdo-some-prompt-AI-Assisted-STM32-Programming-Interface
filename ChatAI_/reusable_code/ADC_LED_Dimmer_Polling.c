/**
 * @file ADC_LED_Dimmer_Polling.c
 * @brief Example: Reads ADC value (PA3) via Polling and uses the result
 * to continuously control the PWM duty cycle of an LED (PB0).
 */

#include "hal_lib.h"

// Assuming PWM is set up on TIM3 Channel 1 (PA6)
// Assuming ADC is set up for Polling (see ADC_Continuous_Conversion_Single_Channel_Polling.c)

/**
 * @brief Continuous loop for reading ADC and setting PWM duty cycle.
 *
 * This function is designed to be called inside the main application loop.
 */
void ADC_LED_Dimmer_Polling_Loop(void)
{
    // The ADC must be running in continuous mode (via ADC_Init_Continuous_Polling)

    // Read the latest ADC value
    uint32_t adc_value = ADC_Read_Continuous_Polling();

    // Check if a valid reading was returned
    if (adc_value != 0)
    {
        // Map 12-bit ADC (0-4095) to Duty Cycle (0-100)
        uint32_t duty_cycle_percent = (adc_value * 100) / 4095;

        // Update PWM duty cycle
        HAL_PWM3_Set_DutyCycle(duty_cycle_percent);
    }

    // Small delay to prevent tight polling loop, adjust as needed
    HAL_Delay(5);
}
