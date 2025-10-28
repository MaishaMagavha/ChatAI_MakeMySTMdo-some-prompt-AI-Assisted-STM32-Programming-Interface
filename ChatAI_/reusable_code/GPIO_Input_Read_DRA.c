/**
 * @file GPIO_Input_Read_DRA.c
 * @brief Reads the state of a GPIO input pin by directly accessing the
 * Input Data Register (IDR), which is faster than the HAL macro.
 *
 * This function bypasses the HAL wrapper to directly check the bit state.
 */

#include "hal_lib.h"

/**
 * @brief Reads the current state of a specified button pin by direct register access.
 *
 * @param GPIOx Pointer to the GPIO Port structure (e.g., GPIOA).
 * @param GPIO_Pin The pin mask (e.g., SW0_PIN or GPIO_PIN_0).
 * @return GPIO_PinState The state of the pin (GPIO_PIN_SET or GPIO_PIN_RESET).
 */
GPIO_PinState GPIO_Input_Read_DirectRegisterAccess(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
    // Check if the pin is set in the Input Data Register (IDR)
    if ((GPIOx->IDR & GPIO_Pin) != (uint32_t)GPIO_PIN_RESET)
    {
        return GPIO_PIN_SET;
    }
    else
    {
        return GPIO_PIN_RESET;
    }
}

/**
 * @brief Example wrapper to read Button 0 (PA0).
 */
GPIO_PinState Read_SW0_DRA(void)
{
    // SW_GPIO_PORT is GPIOA, SW0_PIN is GPIO_PIN_0
    return GPIO_Input_Read_DirectRegisterAccess(SW_GPIO_PORT, SW0_PIN);
}
