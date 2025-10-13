/**
 * @file HAL_Timer_LED_Toggle.c
 * @brief Toggles an LED using a timer interrupt at a specified interval (e.g., 500ms)
 * 
 * This example demonstrates how to use a timer in interrupt mode to toggle
 * an LED periodically without blocking the main program execution.
 */

#include "hal_lib.h"

extern TIM_HandleTypeDef htim3;  // Timer handle (assumed to be initialized elsewhere)

/**
 * @brief Initializes TIM3 to generate an interrupt every 500ms
 * 
 * Assumes system clock is 48MHz
 * To get 500ms period: (Prescaler + 1) * (Period + 1) / Clock = 0.5s
 * Using Prescaler = 47999, Period = 499 gives us 500ms
 * 
 * @return HAL_StatusTypeDef Status of initialization
 */
HAL_StatusTypeDef HAL_Timer_LED_Toggle_Init(void)
{
    TIM_ClockConfigTypeDef sClockSourceConfig = {0};
    TIM_MasterConfigTypeDef sMasterConfig = {0};

    // Enable TIM3 clock
    __HAL_RCC_TIM3_CLK_ENABLE();

    // Configure Timer Base
    htim3.Instance = TIM3;
    htim3.Init.Prescaler = 47999;           // 48MHz / 48000 = 1kHz
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim3.Init.Period = 499;                 // 1kHz / 500 = 2Hz (500ms period)
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // Configure clock source
    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // Configure master mode
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // Enable timer update interrupt
    HAL_NVIC_SetPriority(TIM3_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(TIM3_IRQn);

    // Start timer in interrupt mode
    return HAL_TIM_Base_Start_IT(&htim3);
}

/**
 * @brief Timer period elapsed callback
 * 
 * This function is called automatically by the HAL when the timer
 * reaches its period value. It toggles the LED.
 * 
 * @param htim Pointer to timer handle that triggered the interrupt
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM3)
    {
        // Toggle LED0 (PB0) - adjust LED pin as needed
        HAL_GPIO_TogglePin(LED_GPIO_PORT, LED0_PIN);
    }
}

/**
 * @brief Stops the LED toggle timer
 * 
 * @return HAL_StatusTypeDef Status of operation
 */
HAL_StatusTypeDef HAL_Timer_LED_Toggle_Stop(void)
{
    return HAL_TIM_Base_Stop_IT(&htim3);
}

/**
 * @brief Changes the toggle period
 * 
 * @param period_ms New period in milliseconds (must be > 0)
 * @return HAL_StatusTypeDef Status of operation
 */
HAL_StatusTypeDef HAL_Timer_LED_Toggle_SetPeriod(uint32_t period_ms)
{
    if (period_ms == 0)
    {
        return HAL_ERROR;
    }

    // Stop timer first
    HAL_TIM_Base_Stop_IT(&htim3);

    // Calculate new period value
    // With prescaler = 47999, we have 1kHz tick rate
    // Period = (period_ms * 1000) / 1000 - 1
    uint32_t new_period = period_ms - 1;

    // Update period
    __HAL_TIM_SET_AUTORELOAD(&htim3, new_period);

    // Restart timer
    return HAL_TIM_Base_Start_IT(&htim3);
}

/**
 * @brief TIM3 interrupt handler
 * 
 * This must be defined in the main application or stm32f0xx_it.c file
 */
/*
void TIM3_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim3);
}
*/
