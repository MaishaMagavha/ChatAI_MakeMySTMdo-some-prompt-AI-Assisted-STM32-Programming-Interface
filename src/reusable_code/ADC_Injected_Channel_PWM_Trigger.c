/**
 * @file ADC_Injected_Channel_PWM_Trigger.c
 * @brief Configures ADC1 Injected Channel to be triggered by a Timer (e.g., TIM1) PWM signal.
 *
 * This is typically used for synchronization, such as current sensing in motor control.
 * We will use TIM1_TRGO (Timer 1 Trigger Output) as the trigger source.
 */

#include "hal_lib.h"

extern ADC_HandleTypeDef hadc1; // Assume handle is initialized
extern TIM_HandleTypeDef htim1; // Assuming TIM1 handle is used

/**
 * @brief Configures ADC1 Injected Channel 3 (PA3) to be triggered by TIM1 TRGO.
 *
 * @return HAL_StatusTypeDef Status of the configuration.
 */
HAL_StatusTypeDef ADC_Init_Injected_Channel_PWM_Trigger(void)
{
    // Ensure ADC is initialized (e.g., call HAL_ADC_Init_Single_Channel() first)
    if (hadc1.Instance == NULL) return HAL_ERROR;

    ADC_ChannelConfTypeDef sConfig = {0};
    ADC_InjectionConfTypeDef sConfigInjected = {0};

    // --- 1. Configure Timer Trigger (TIM1 must be initialized separately) ---
    // Example: TIM1 setup to generate trigger signal (TRGO) on update or master mode
    // (This part is often handled in a separate TIM init function, but shown here for context)
    TIM_MasterConfigTypeDef sMasterConfig = {0};
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE; // Trigger on Update Event
    sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig);

    // --- 2. Configure Injected Channel 1 ---
    sConfigInjected.InjectedChannel = ADC_CHANNEL_3; // PA3
    sConfigInjected.InjectedRank = ADC_INJECTED_RANK_1;
    sConfigInjected.InjectedSamplingTime = ADC_SAMPLETIME_601CYCLES_5;
    sConfigInjected.InjectedSingleDiff = ADC_SINGLE_ENDED;
    sConfigInjected.InjectedNbrOfConversion = 1;
    sConfigInjected.InjectedDiscontinuousConvMode = DISABLE;
    sConfigInjected.AutoInjectedConv = DISABLE;
    sConfigInjected.QueueInjectedContext = DISABLE;
    sConfigInjected.ExternalTrigInjecConv = ADC_EXTERNALTRIGINJECCONV_T1_TRGO; // Use TIM1 TRGO
    sConfigInjected.ExternalTrigInjecConvEdge = ADC_EXTERNALTRIGINJECCONVEDGE_RISING;
    sConfigInjected.InjectedOffset = 0;

    if (HAL_ADCEx_InjectedConfigChannel(&hadc1, &sConfigInjected) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // 3. Start the Injected Conversion (wait for trigger)
    return HAL_ADCEx_InjectedStart(&hadc1);

    // Note: Use HAL_ADCEx_InjectedGetValue() to read the result,
    // or HAL_ADCEx_InjectedConvCpltCallback() if using interrupts.
}

uint32_t ADC_Read_Injected_Value(void)
{
    return HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_1);
}
