/**
 * @file ADC_Analog_Watchdog.c
 * @brief Initializes ADC1 and configures the Analog Watchdog (AWD).
 *
 * The AWD monitors the analog voltage on a specific channel (PA3/ADC_IN3)
 * and triggers an interrupt if the measured value falls outside
 * defined upper and lower thresholds.
 */

#include "hal_lib.h"

extern ADC_HandleTypeDef hadc1; // Assume handle is initialized via hal_adc.c

/**
 * @brief Configures the ADC Analog Watchdog for channel 3 (PA3).
 *
 * @param low_threshold The lower boundary for the watchdog (0-4095).
 * @param high_threshold The upper boundary for the watchdog (0-4095).
 * @return HAL_StatusTypeDef Status of the configuration.
 */
HAL_StatusTypeDef ADC_Init_Analog_Watchdog(uint32_t low_threshold, uint32_t high_threshold)
{
    // Ensure ADC is initialized (e.g., call HAL_ADC_Init_Single_Channel() first)
    if (hadc1.Instance == NULL) return HAL_ERROR;

    ADC_AnalogWDGConfTypeDef AnalogWDGConfig = {0};

    // 1. Configure the Watchdog parameters
    AnalogWDGConfig.WatchdogMode = ADC_ANALOGWATCHDOG_SINGLE_REG; // Single channel monitoring
    AnalogWDGConfig.Channel = ADC_CHANNEL_3; // Monitoring PA3
    AnalogWDGConfig.ITMode = ENABLE; // Enable interrupt generation
    AnalogWDGConfig.HighThreshold = high_threshold;
    AnalogWDGConfig.LowThreshold = low_threshold;
    AnalogWDGConfig.SingleStart = ADC_AWD_SINGLE_CONV; // Apply only to the regular channel 1

    if (HAL_ADC_AnalogWDGConfig(&hadc1, &AnalogWDGConfig) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // 2. Enable ADC Interrupt (if not already done)
    // The user must enable the ADC global interrupt in the NVIC later.
    // HAL_NVIC_SetPriority(ADC1_IRQn, 0, 0);
    // HAL_NVIC_EnableIRQ(ADC1_IRQn);

    // Note: The callback HAL_ADC_LevelOutOfWindowCallback() handles the trigger.

    return HAL_OK;
}

// User-defined callback example (must be defined elsewhere):
/*
void HAL_ADC_LevelOutOfWindowCallback(ADC_HandleTypeDef* hadc)
{
    // Toggle an LED or set a fault flag when voltage is out of range
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
}
*/
