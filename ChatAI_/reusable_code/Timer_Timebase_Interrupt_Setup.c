/**
 * @file HAL_Timer_Interrupt.c
 * @brief Initializes a Timer (TIM3) to generate an interrupt (Update Event)
 * periodically, enabling non-blocking timing.
 */

#include "hal_lib.h"

extern TIM_HandleTypeDef htim3; // Timer handle from hal_timer_pwm.c

/**
 * @brief Initializes TIM3 and starts it in Interrupt mode.
 *
 * @param prescaler The prescaler value.
 * @param period The auto-reload value.
 * @return HAL_StatusTypeDef Status of the initiation.
 */
HAL_StatusTypeDef HAL_Timer_Init_Interrupt(uint16_t prescaler, uint32_t period)
{
    HAL_StatusTypeDef status;

    // 1. Initialize Time Base
    status = HAL_Timer3_Init_Base(prescaler, period);
    if (status != HAL_OK) return status;

    // 2. Enable Timer Interrupt (NVIC)
    // User must enable TIM3_IRQn in NVIC and implement the handler.
    // HAL_NVIC_SetPriority(TIM3_IRQn, 0, 0);
    // HAL_NVIC_EnableIRQ(TIM3_IRQn);

    // 3. Start the Timer in Interrupt mode
    return HAL_TIM_Base_Start_IT(&htim3);
}

/**
 * @brief Timer Update Event callback function.
 *
 * This function is called by the HAL after the timer reaches its period.
 * @param htim Pointer to the Timer handle structure.
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM3)
    {
        // Example: Toggle LED0 (PB0) every time the timer overflows
        HAL_GPIO_TogglePin(LED_GPIO_PORT, LED0_PIN);
    }
}
