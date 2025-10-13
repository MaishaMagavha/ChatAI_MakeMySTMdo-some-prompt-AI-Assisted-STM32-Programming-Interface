/**
 * @file ADC_Continuous_Conversion_Single_Channel_Interrupt.c
 * @brief Sets up ADC1 for continuous conversion on a single channel (PA3)
 * with results handled via the End-of-Conversion Interrupt.
 */

#include "hal_lib.h"

extern ADC_HandleTypeDef hadc1; // Assume handle is initialized
volatile uint32_t adc_latest_value = 0; // Global variable to store the latest result

/**
 * @brief Configures ADC1 for Continuous Interrupt-based conversion on channel 3 (PA3).
 *
 * @return HAL_StatusTypeDef Status of the initiation.
 */
HAL_StatusTypeDef ADC_Init_Continuous_Interrupt(void)
{
    // 1. Modify ADC handle settings for continuous mode
    hadc1.Init.ContinuousConvMode = ENABLE;
    hadc1.Init.DMAContinuousRequests = DISABLE; // Interrupt mode does not use DMA

    if (HAL_ADC_Init(&hadc1) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // 2. Enable ADC Interrupt
    // User must enable ADC1_IRQn in NVIC and implement the handler.
    // HAL_NVIC_SetPriority(ADC1_IRQn, 0, 0);
    // HAL_NVIC_EnableIRQ(ADC1_IRQn);

    // 3. Start ADC conversion in Interrupt mode
    return HAL_ADC_Start_IT(&hadc1);

    // Note: The result must be retrieved in the callback function.
}

/**
 * @brief ADC End of Conversion (EOC) callback function.
 *
 * This function is automatically called by the HAL after a conversion finishes
 * when ADC is running in Interrupt or Continuous Interrupt mode.
 * @param hadc Pointer to the ADC handle structure.
 */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    if (hadc->Instance == ADC1)
    {
        // Get the latest converted value
        adc_latest_value = HAL_ADC_GetValue(hadc);
    }
}
