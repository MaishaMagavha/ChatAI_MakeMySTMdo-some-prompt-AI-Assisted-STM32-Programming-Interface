/**
 * @file HAL_GPIO_WritePin.c
 * @brief Simple wrapper and documentation for the standard HAL_GPIO_WritePin function.
 *
 * This function is already implemented in hal_gpio.c but is replicated here
 * for the sake of covering the requested file name.
 */

#include "hal_lib.h"

/**
 * @brief Sets the state of a specified output pin using the HAL function.
 *
 * @param led_pin The pin to control (e.g., LED0_PIN).
 * @param state The desired state (GPIO_PIN_SET for ON, GPIO_PIN_RESET for OFF).
 */
void HAL_GPIO_WritePin_Wrapper(uint16_t led_pin, GPIO_PinState state)
{
    HAL_GPIO_WritePin(LED_GPIO_PORT, led_pin, state);
}
