/**
 * @file HAL_Timer_Counter_Mode.c
 * @brief Initializes a Timer (TIM3) for basic periodic counting (time-base).
 *
 * This timer is useful for simple delays, non-blocking timekeeping, or
 * as a master synchronization source.
 */

#include "hal_lib.h"

extern TIM_HandleTypeDef htim3; // Timer handle from hal_timer_pwm.c

/**
 * @brief Initializes TIM3 as a basic counter with a periodic update event.
 *
 * @param prescaler The prescaler value.
 * @param period The auto-reload value.
 * @return HAL_StatusTypeDef Status of the initialization.
 */
HAL_StatusTypeDef HAL_Timer_Init_Counter(uint16_t prescaler, uint32_t period)
{
    // Functionality is available in hal_timer_pwm.c: HAL_Timer3_Init_Base
    return HAL_Timer3_Init_Base(prescaler, period);
}

/**
 * @brief Starts the Timer counter.
 *
 * @return HAL_StatusTypeDef Status of the start operation.
 */
HAL_StatusTypeDef HAL_Timer_Start_Counter(void)
{
    return HAL_TIM_Base_Start(&htim3);
}

/**
 * @brief Stops the Timer counter.
 *
 * @return HAL_StatusTypeDef Status of the stop operation.
 */
HAL_StatusTypeDef HAL_Timer_Stop_Counter(void)
{
    return HAL_TIM_Base_Stop(&htim3);
}
