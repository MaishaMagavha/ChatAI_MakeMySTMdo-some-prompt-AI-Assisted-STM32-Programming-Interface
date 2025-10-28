/**
 * @file DAC_init.c
 * @brief Initializes the DAC1 peripheral Channel 1 (PA4) using the basic
 * initialization from hal_dac.c, included here for clarity/re-use.
 */

#include "hal_lib.h"

// Note: Functionality provided by HAL_DAC_Init_Channel1 in hal_dac.c
// Re-implementing for a dedicated file name as requested.
extern DAC_HandleTypeDef hdac1;

/**
 * @brief Initializes the DAC1 peripheral Channel 1.
 *
 * Pin: PA4 (DAC1_OUT1) is configured as Analog output.
 *
 * @return HAL_StatusTypeDef The status of the initialization.
 */
HAL_StatusTypeDef DAC_init_basic(void)
{
    DAC_ChannelConfTypeDef sConfig = {0};
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 1. Enable Clocks
    __HAL_RCC_DAC1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    // 2. Configure GPIO Pin PA4 as Analog (DAC Output)
    GPIO_InitStruct.Pin = GPIO_PIN_4;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 3. Configure the DAC peripheral
    hdac1.Instance = DAC1;
    if (HAL_DAC_Init(&hdac1) != HAL_OK) return HAL_ERROR;

    // 4. Configure DAC Channel 1
    sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
    sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
    if (HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_1) != HAL_OK) return HAL_ERROR;

    // 5. Start the DAC Channel and set initial value to 0
    if (HAL_DAC_Start(&hdac1, DAC_CHANNEL_1) != HAL_OK) return HAL_ERROR;
    return HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, 0);
}
