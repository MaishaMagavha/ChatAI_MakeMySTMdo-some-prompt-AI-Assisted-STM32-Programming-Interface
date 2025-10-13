/**
 * @file ADC_MultiChannel_Without_DMA.c
 * @brief Sets up ADC1 for multi-channel conversion in polling mode.
 *
 * Converts three regular channels sequentially: PA3 (ADC_IN3), PA4 (ADC_IN4), PA5 (ADC_IN5).
 */

#include "hal_lib.h"

extern ADC_HandleTypeDef hadc1; // Assume handle is initialized

#define NUM_ADC_CHANNELS 3
typedef enum {
    ADC_CHANNEL_POTENTIOMETER = 0, // PA3
    ADC_CHANNEL_TEMPERATURE,       // PA4
    ADC_CHANNEL_LIGHT,             // PA5
    // ... add more as needed
} ADC_Channel_Index;

volatile uint32_t adc_results[NUM_ADC_CHANNELS];

/**
 * @brief Configures ADC1 for sequential conversion of multiple regular channels.
 *
 * Pins: PA3, PA4, PA5 configured as Analog inputs.
 * @return HAL_StatusTypeDef Status of the configuration.
 */
HAL_StatusTypeDef ADC_Init_MultiChannel(void)
{
    ADC_ChannelConfTypeDef sConfig = {0};
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 1. Configure GPIO Pins PA3, PA4, PA5 as Analog
    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 2. Configure the ADC peripheral for Scan mode
    // Assumes basic ADC initialization is done (hadc1.Instance, ClockPrescaler, etc.)
    hadc1.Init.ScanConvMode = ADC_SCAN_ENABLE; // Enable scan mode
    hadc1.Init.ContinuousConvMode = DISABLE;   // Single conversion mode
    hadc1.Init.NbrOfConversion = NUM_ADC_CHANNELS;
    if (HAL_ADC_Init(&hadc1) != HAL_OK) return HAL_ERROR;

    // 3. Configure Channel 3 (Rank 1)
    sConfig.Channel = ADC_CHANNEL_3;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_601CYCLES_5;
    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) return HAL_ERROR;

    // 4. Configure Channel 4 (Rank 2)
    sConfig.Channel = ADC_CHANNEL_4;
    sConfig.Rank = ADC_REGULAR_RANK_2;
    sConfig.SamplingTime = ADC_SAMPLETIME_601CYCLES_5;
    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) return HAL_ERROR;

    // 5. Configure Channel 5 (Rank 3)
    sConfig.Channel = ADC_CHANNEL_5;
    sConfig.Rank = ADC_REGULAR_RANK_3;
    sConfig.SamplingTime = ADC_SAMPLETIME_601CYCLES_5;
    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) return HAL_ERROR;

    return HAL_OK;
}

/**
 * @brief Performs a full sequence conversion in blocking mode and stores results.
 */
void ADC_Read_MultiChannel_Polling(void)
{
    uint32_t i;

    // Start conversion
    if (HAL_ADC_Start(&hadc1) != HAL_OK) return;

    // Poll for the completion of the entire sequence
    if (HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY) == HAL_OK)
    {
        // Read results sequentially (Note: some devices require reading in the loop)
        for (i = 0; i < NUM_ADC_CHANNELS; i++)
        {
            adc_results[i] = HAL_ADC_GetValue(&hadc1);
        }
    }

    HAL_ADC_Stop(&hadc1);
}
