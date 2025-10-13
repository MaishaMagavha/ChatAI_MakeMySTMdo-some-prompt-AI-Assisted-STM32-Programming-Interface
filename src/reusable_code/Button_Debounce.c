/**
 * @file Button_Debounce.c
 * @brief Implements a basic software debouncing function for a button press.
 *
 * This polling function waits for the button state to stabilize over a small delay.
 */

#include "hal_lib.h"

#define DEBOUNCE_DELAY_MS 50 // Standard delay for mechanical buttons

/**
 * @brief Reads the button state with software debouncing.
 *
 * This function waits for the button to be pressed, waits for the debounce period,
 * then checks again to confirm the press is stable.
 *
 * @param button_pin The pin to check (e.g., SW0_PIN).
 * @return bool True if a stable button press is detected, false otherwise.
 */
bool Button_Read_Debounced(uint16_t button_pin)
{
    GPIO_PinState initial_state;

    // 1. Read the current state
    initial_state = HAL_GPIO_ReadPin(SW_GPIO_PORT, button_pin);

    // 2. Check if the button is currently pressed (assuming active high/PULLDOWN)
    if (initial_state == GPIO_PIN_SET)
    {
        // 3. Wait for the debounce period
        HAL_Delay(DEBOUNCE_DELAY_MS);

        // 4. Check the state again
        if (HAL_GPIO_ReadPin(SW_GPIO_PORT, button_pin) == GPIO_PIN_SET)
        {
            // Stable press detected
            return true;
        }
    }

    return false;
}
