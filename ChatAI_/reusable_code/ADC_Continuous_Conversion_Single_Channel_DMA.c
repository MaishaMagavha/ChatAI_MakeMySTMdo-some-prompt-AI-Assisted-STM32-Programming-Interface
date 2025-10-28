/**
 * @file ADC_Continuous_Conversion_Single_Channel_DMA.c
 * @brief Sets up ADC1 for continuous conversion on a single channel (PA3)
 * with results transferred automatically via DMA.
 */

#include "hal_lib.h"

extern ADC_HandleTypeDef hadc1; // Assume handle is initialized
extern DMA_HandleTypeDef hdma_adc1; // DMA handle instance

/**
 * @brief Initializes the DMA channel for ADC1.
 */
static void ADC_DMA_Init(void)
{
    // 1. DMA controller clock enable
    __HAL_RCC_DMA1_CLK_ENABLE(); // Assuming DMA1 is used

    // 2. Configure DMA handle
    hdma_adc1.Instance = DMA1_Channel1; // Example: use DMA1 Channel 1
    hdma_adc1.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_adc1.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_adc1.Init.MemInc = DMA_MINC_ENABLE; // Increment memory address
    hdma_adc1.Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD; // ADC is 32-bit for transfer
    hdma_adc1.Init.MemDataAlignment = DMA_MDATAALIGN_WORD;
    hdma_adc1.Init.Mode = DMA_CIRCULAR; // Continuous conversion requires circular mode
    hdma_adc1.Init.Priority = DMA_PRIORITY_LOW;

    HAL_DMA_Init(&hdma_adc1);

    // 3. Link DMA handle to ADC handle
    __HAL_LINKDMA(&hadc1, DMA_Handle, hdma_adc1);

    // 4. DMA Interrupt settings
    // User must enable DMA1_Channel1_IRQn in NVIC and implement the handler.
    // HAL_NVIC_SetPriority(DMA1_Channel1_IRQn, 0, 0);
    // HAL_NVIC_EnableIRQ(DMA1_Channel1_IRQn);
}

/**
 * @brief Configures ADC1 for Continuous DMA-based conversion on channel 3 (PA3).
 *
 * @param pData Pointer to the memory buffer to store ADC results.
 * @param length The size of the buffer (number of 32-bit words).
 * @return HAL_StatusTypeDef Status of the initiation.
 */
HAL_StatusTypeDef ADC_Init_Continuous_DMA(uint32_t *pData, uint32_t length)
{
    // 1. Initialize DMA first
    ADC_DMA_Init();

    // 2. Modify ADC handle settings for continuous mode and DMA
    hadc1.Init.ContinuousConvMode = ENABLE;
    hadc1.Init.DMAContinuousRequests = ENABLE;

    if (HAL_ADC_Init(&hadc1) != HAL_OK)
    {
        return HAL_ERROR;
    }
    
    // Ensure channel configuration is done (e.g., call HAL_ADC_Init_Single_Channel())

    // 3. Start ADC conversion and DMA transfer in Circular mode
    // HAL_ADC_Start_DMA will use the settings already configured in hadc1.
    return HAL_ADC_Start_DMA(&hadc1, pData, length);

    // Note: The data buffer 'pData' will be continuously updated by the DMA.
}
