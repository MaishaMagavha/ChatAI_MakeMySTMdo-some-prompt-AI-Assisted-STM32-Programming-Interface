/**
 * @file DAC_PWM.c
 * @brief Configures DAC1 Channel 1 (PA4) to be triggered by a Timer (e.g., TIM2)
 * that is also generating a PWM output.
 *
 * This is primarily used for synchronized DAC updates, often in complex
 * waveform generation or control systems.
 */

#include "hal_lib.h"

extern DAC_HandleTypeDef hdac1;
extern TIM_HandleTypeDef htim2; // Example Timer for PWM and DAC trigger

/**
 * @brief Configures DAC1 Channel 1 to be triggered by TIM2's PWM output signal.
 *
 * This function assumes TIM2 is already set up for PWM generation.
 * @return HAL_StatusTypeDef Status of the configuration.
 */
HAL_StatusTypeDef DAC_PWM_Init(void)
{
    DAC_ChannelConfTypeDef sConfig = {0};

    // 1. Ensure GPIO and DAC base init is done (e.g., call DAC_init_basic())

    // 2. Configure DAC Trigger
    // Assuming TIM2 is configured to trigger DAC on its TRGO output.
    sConfig.DAC_Trigger = DAC_TRIGGER_T2_TRGO; // Timer 2 TRGO as trigger
    sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
    
    if (HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_1) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // --- 3. Timer (PWM) Configuration (Example using TIM2) ---
    // Note: The user's main code must initialize TIM2 for PWM and set the TRGO source.
    /*
    TIM_MasterConfigTypeDef sMasterConfig = {0};
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE; // Or TIM_TRGO_OC1REF (for PWM)
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig);
    */

    // 4. Start the DAC Channel
    return HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);
}
