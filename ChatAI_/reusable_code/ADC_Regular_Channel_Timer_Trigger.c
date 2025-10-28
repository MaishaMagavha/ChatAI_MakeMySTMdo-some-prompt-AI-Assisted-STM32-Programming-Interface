/**
 * @file ADC_Timer_Trigger.c
 * @brief Configures ADC1 Regular Channel to be triggered by a Timer (e.g., TIM3).
 *
 * This allows for precise, periodic sampling of analog signals.
 * We will use TIM3_TRGO (Timer 3 Trigger Output) as the trigger source.
 */

#include "hal_lib.h"

extern ADC_HandleTypeDef hadc1; // Assume handle is initialized
extern TIM_HandleTypeDef htim3; // Assuming TIM3 handle is used

/**
 * @brief Configures ADC1 Regular Channel 3 (PA3) to be triggered by TIM3 TRGO.
 *
 * @return HAL_StatusTypeDef Status of the configuration.
 */
HAL_StatusTypeDef ADC_Init_Timer_Trigger(void)
{
    // Ensure ADC is initialized (e.g., call HAL_ADC_Init_Single_Channel() first)
    if (hadc1.Instance == NULL) return HAL_ERROR;

    // --- 1. Configure Timer Trigger (TIM3 must be initialized separately) ---
    // Example: TIM3 setup to generate trigger signal (TRGO) on update event
    // (This ensures the trigger occurs periodically based on the timer frequency)
    TIM_MasterConfigTypeDef sMasterConfig = {0};
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE; // Trigger on Update Event
    sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig);

    // --- 2. Configure ADC External Trigger ---
    hadc1.Init.ExternalTrigConv = ADC_EXTERNALTRIGCONV_T3_TRGO; // Use TIM3 TRGO
    hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING; // Trigger on rising edge

    if (HAL_ADC_Init(&hadc1) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // 3. Start the ADC conversion (wait for trigger from TIM3)
    return HAL_ADC_Start(&hadc1);

    // Note: The conversion will repeat based on the timer rate if ContinuousConvMode is enabled.
}
