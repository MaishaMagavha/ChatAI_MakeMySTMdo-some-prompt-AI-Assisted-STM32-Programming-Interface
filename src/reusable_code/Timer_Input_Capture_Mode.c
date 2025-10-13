/**
 * @file Timer_Input_Capture_Mode.c
 * @brief Configures a Timer (TIM3) for Input Capture Mode.
 *
 * This mode is used to measure the period, frequency, or duty cycle of an
 * external signal on a pin (PA6 / TIM3_CH1).
 */

#include "hal_lib.h"

extern TIM_HandleTypeDef htim3; // Timer handle from hal_timer_pwm.c

// Variables to store the capture results
volatile uint32_t CaptureValue = 0;
volatile uint32_t PeriodValue = 0;

/**
 * @brief Initializes TIM3 Channel 1 for Input Capture Mode.
 *
 * Pin: PA6 (TIM3_CH1) configured as Alternate Function.
 * @return HAL_StatusTypeDef Status of the initialization.
 */
HAL_StatusTypeDef Timer_Init_Input_Capture(void)
{
    TIM_IC_InitTypeDef sConfigIC = {0};
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 1. Initialize Time Base (e.g., to 1MHz clock)
    HAL_Timer3_Init_Base(71, 0xFFFF); // Use max period

    // 2. Configure GPIO Pin PA6 as Alternate Function (TIM3_CH1)
    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitStruct.Pin = GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF2_TIM3;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 3. Configure Input Capture Channel 1
    sConfigIC.ICPolarity = TIM_INPUTCHANNELPOLARITY_RISING; // Capture on rising edge
    sConfigIC.ICSelection = TIM_ICSELECTION_DIRECTTI; // Direct input from pin
    sConfigIC.ICPrescaler = TIM_ICPSC_DIV1;
    sConfigIC.ICFilter = 0; // No filter

    if (HAL_TIM_IC_ConfigChannel(&htim3, &sConfigIC, TIM_CHANNEL_1) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // 4. Enable Timer Input Capture Interrupt (NVIC)
    // User must enable TIM3_IRQn in NVIC and implement the handler.

    // 5. Start the Timer in Input Capture Interrupt mode
    return HAL_TIM_IC_Start_IT(&htim3, TIM_CHANNEL_1);
}

/**
 * @brief Timer Input Capture callback function.
 *
 * This function is called by the HAL every time an edge is detected.
 * @param htim Pointer to the Timer handle structure.
 */
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM3 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
    {
        uint32_t current_capture = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);

        if (CaptureValue != 0)
        {
            // Calculate the period (time between two rising edges)
            if (current_capture > CaptureValue)
            {
                PeriodValue = current_capture - CaptureValue;
            }
            else
            {
                // Handle overflow: (Period max + 1) - previous + current
                PeriodValue = (0xFFFF + 1) - CaptureValue + current_capture;
            }

            // Frequency = Timer Clock / PeriodValue
            // (e.g., 1,000,000 Hz / PeriodValue)
        }

        // Toggle polarity for the next capture (to measure duty cycle)
        __HAL_TIM_SET_IC_POLARITY(htim, TIM_CHANNEL_1, TIM_INPUTCHANNELPOLARITY_FALLING);

        // Store current value for next calculation
        CaptureValue = current_capture;
    }
}
