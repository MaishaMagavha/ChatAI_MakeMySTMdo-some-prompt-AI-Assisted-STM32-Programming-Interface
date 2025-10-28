/**
 * @file HAL_GPIO_ReadPin.c
 * @brief Simple wrapper and documentation for the standard HAL_GPIO_ReadPin function.
 *
 * This function is already implemented in hal_gpio.c but is replicated here
 * for the sake of covering the requested file name.
 */

#include "hal_lib.h"

/**
 * @brief Reads the current state of a specified pin using the HAL function.
 *
 * @param button_pin The pin to read (e.g., SW0_PIN).
 * @return GPIO_PinState The state of the pin (GPIO_PIN_SET or GPIO_PIN_RESET).
 */
GPIO_PinState HAL_GPIO_ReadPin_Wrapper(uint16_t button_pin)
{
    return HAL_GPIO_ReadPin(SW_GPIO_PORT, button_pin);
}
