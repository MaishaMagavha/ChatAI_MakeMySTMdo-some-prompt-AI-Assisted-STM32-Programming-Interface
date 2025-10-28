/**
 * @file HAL_GPIO_TogglePin.c
 * @brief Simple wrapper and documentation for the standard HAL_GPIO_TogglePin function.
 *
 * Provides a clean interface to flip the state of an output pin.
 */

#include "hal_lib.h"

/**
 * @brief Toggles the output state of a specified output pin.
 *
 * @param output_pin The pin to toggle (e.g., LED0_PIN).
 */
void HAL_GPIO_TogglePin_Wrapper(uint16_t output_pin)
{
    HAL_GPIO_TogglePin(LED_GPIO_PORT, output_pin);
}
