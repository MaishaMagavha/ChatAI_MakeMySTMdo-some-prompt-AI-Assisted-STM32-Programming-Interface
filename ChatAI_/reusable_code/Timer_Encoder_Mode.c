/**
 * @file Timer_Encoder_Mode.c
 * @brief Configures a Timer (TIM2) in Encoder Interface Mode.
 *
 * This mode is used to read quadrature encoders for motor position sensing.
 * Pins: PA5 (TIM2_CH1), PB3 (TIM2_CH2 - assumed pin for this example).
 */

#include "hal_lib.h"

TIM_HandleTypeDef htim2_encoder; // Dedicated handle for encoder

/**
 * @brief Initializes TIM2 in Encoder Mode.
 *
 * Pins: PA5 (TIM2_CH1) and PB3 (TIM2_CH2).
 * @return HAL_StatusTypeDef Status of the initialization.
 */
HAL_StatusTypeDef Timer_Init_Encoder_Mode(void)
{
    TIM_Encoder_InitTypeDef sConfig = {0};
    TIM_MasterConfigTypeDef sMasterConfig = {0};
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 1. Enable Clocks (TIM2, GPIOA, GPIOB)
    __HAL_RCC_TIM2_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    // 2. Configure GPIO Pins (PA5 and PB3 as Alternate Function)
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP; // Use pull-ups for stability
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    // Assuming AF2 for TIM2_CH1 on PA5
    GPIO_InitStruct.Alternate = GPIO_AF2_TIM2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_3;
    // Assuming AF2 for TIM2_CH2 on PB3
    GPIO_InitStruct.Alternate = GPIO_AF2_TIM2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 3. Configure Timer for Encoder Mode
    htim2_encoder.Instance = TIM2;
    htim2_encoder.Init.Prescaler = 0;
    htim2_encoder.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2_encoder.Init.Period = 0xFFFF; // Max period for position tracking
    htim2_encoder.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;

    sConfig.EncoderMode = TIM_ENCODERMODE_TI12; // Both T1 and T2 inputs used
    sConfig.IC1Polarity = TIM_INPUTCHANNELPOLARITY_RISING;
    sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
    sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
    sConfig.IC1Filter = 10; // Simple noise filter

    sConfig.IC2Polarity = TIM_INPUTCHANNELPOLARITY_RISING;
    sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
    sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
    sConfig.IC2Filter = 10;

    if (HAL_TIM_Encoder_Init(&htim2_encoder, &sConfig) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // 4. Start the Encoder interface
    HAL_TIM_Encoder_Start(&htim2_encoder, TIM_CHANNEL_ALL);

    // Optional: Reset the initial count
    __HAL_TIM_SET_COUNTER(&htim2_encoder, 0);

    return HAL_OK;
}

/**
 * @brief Reads the current encoder count.
 *
 * @return int32_t The current raw encoder count.
 */
int32_t Timer_Read_Encoder_Count(void)
{
    // The counter is 16-bit, but reading as 32-bit is safer in some architectures.
    return (int32_t)__HAL_TIM_GET_COUNTER(&htim2_encoder);
}
