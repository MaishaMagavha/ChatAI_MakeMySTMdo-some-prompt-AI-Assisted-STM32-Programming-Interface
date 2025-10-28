/**
 * @file HAL_GPIO_EXTERNAL_INTERRUPT_ISR_HANDLER.c
 * @brief Implementation for initializing a GPIO pin for External Interrupt (EXTI)
 * and the associated HAL ISR handler and callback.
 *
 * We will configure Button SW0 (PA0) to trigger an external interrupt.
 */

#include "hal_lib.h"

/**
 * @brief Initializes the GPIO pin for SW0 (PA0) as an External Interrupt source.
 *
 * Pin: PA0 is configured as Input with Pull-Down.
 * Interrupt: Triggers on the Rising edge (when button is pressed).
 */
void HAL_GPIO_Init_EXTI_SW0(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 1. Enable Clocks for GPIOA and SYSCFG (required for EXTI line selection)
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_SYSCFG_CLK_ENABLE();

    // 2. Configure GPIO Pin PA0 for EXTI
    GPIO_InitStruct.Pin = SW0_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING; // Interrupt on Rising Edge
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;       // Use Pull-Down

    HAL_GPIO_Init(SW_GPIO_PORT, &GPIO_InitStruct);

    // 3. Enable the EXTI line 0 interrupt in the NVIC
    // EXTI Line 0 (PA0, PB0, etc.) maps to EXTI0_IRQn
    HAL_NVIC_SetPriority(EXTI0_IRQn, 5, 0); // Set priority
    HAL_NVIC_EnableIRQ(EXTI0_IRQn); // Enable IRQ

    // Note: The main EXTI0_IRQn handler must be implemented in the startup file.
}

/**
 * @brief EXTI line detection callback (Weakly defined in HAL, must be implemented).
 *
 * This function is called from the generic HAL_GPIO_EXTI_IRQHandler().
 * @param GPIO_Pin The pin that triggered the interrupt.
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == SW0_PIN)
    {
        // Action to perform when SW0 is pressed
        HAL_GPIO_TogglePin(LED_GPIO_PORT, LED0_PIN);
    }
}

// Note: The specific IRQ handler for this line should be defined in the main code, e.g.:
/*
void EXTI0_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(SW0_PIN);
}
*/
