/**
 * @file ADC_LED_Dimmer_DMA.c
 * @brief Example: Reads ADC value (PA3) via DMA and uses the result
 * to continuously control the PWM duty cycle of an LED (PB0).
 *
 * This file combines ADC DMA reading with PWM duty cycle updating.
 * It relies on the PWM and DMA configurations established elsewhere.
 */

#include "hal_lib.h"

// Assuming PWM is set up on TIM3 Channel 1 (PA6)
extern TIM_HandleTypeDef htim3;
// Assuming ADC is set up for DMA (see ADC_Continuous_Conversion_Single_Channel_DMA.c)
extern ADC_HandleTypeDef hadc1;

#define ADC_DMA_BUFFER_SIZE 1
volatile uint32_t adc_dma_buffer[ADC_DMA_BUFFER_SIZE];

/**
 * @brief Sets up ADC DMA reading and PWM to continuously dim an LED.
 *
 * @return HAL_StatusTypeDef Status of the setup.
 */
HAL_StatusTypeDef ADC_LED_Dimmer_DMA_Init(void)
{
    // 1. Initialize ADC in Continuous DMA mode (using PA3, requires DMA setup)
    // Assumes HAL_ADC_Init_Single_Channel() was called earlier.
    if (ADC_Init_Continuous_DMA(adc_dma_buffer, ADC_DMA_BUFFER_SIZE) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // 2. Initialize PWM (e.g., on TIM3 Channel 1 / PA6)
    // Assumes HAL_PWM3_Init_Channel1() was called earlier.

    // Note: The magic happens in the DMA Half/Complete Callbacks.
    return HAL_OK;
}

/**
 * @brief DMA Half Transfer Complete Callback.
 *
 * This callback is called when half the buffer is filled.
 */
void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef* hadc)
{
    if (hadc->Instance == ADC1)
    {
        // Update PWM duty cycle based on the first half of the buffer
        uint32_t adc_value = adc_dma_buffer[0]; // Or process half the buffer
        // Map 12-bit ADC (0-4095) to Duty Cycle (0-100)
        uint32_t duty_cycle_percent = (adc_value * 100) / 4095;
        HAL_PWM3_Set_DutyCycle(duty_cycle_percent);
    }
}

/**
 * @brief DMA Full Transfer Complete Callback.
 *
 * This callback is called when the full buffer is filled.
 */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    if (hadc->Instance == ADC1)
    {
        // Update PWM duty cycle based on the second half of the buffer
        uint32_t adc_value = adc_dma_buffer[0]; // Or process the second half of the buffer
        uint32_t duty_cycle_percent = (adc_value * 100) / 4095;
        HAL_PWM3_Set_DutyCycle(duty_cycle_percent);
    }
}
