/**
 * @file Button_Debounce_With_Delay.c
 * @brief Implements a button press detection that also waits for the button
 * to be released (edge-triggered style) and includes a confirmation delay.
 */

#include "hal_lib.h"

#define DEBOUNCE_DELAY_MS 20 // Confirmation delay after initial press
#define POST_RELEASE_DELAY_MS 100 // Delay after release to prevent immediate re-trigger

/**
 * @brief Reads the button state with debouncing and waits for release.
 *
 * This function is typically used in a main polling loop to trigger an event once per press.
 *
 * @param button_pin The pin to check (e.g., SW0_PIN).
 * @return bool True if a stable, single button press is detected.
 */
bool Button_Read_Single_Press_Debounced(uint16_t button_pin)
{
    // 1. Detect initial press
    if (HAL_GPIO_ReadPin(SW_GPIO_PORT, button_pin) == GPIO_PIN_SET)
    {
        // 2. Wait for confirmation delay
        HAL_Delay(DEBOUNCE_DELAY_MS);

        // 3. Re-check for stable press
        if (HAL_GPIO_ReadPin(SW_GPIO_PORT, button_pin) == GPIO_PIN_SET)
        {
            // 4. Wait for button to be released (blocking release wait)
            while (HAL_GPIO_ReadPin(SW_GPIO_PORT, button_pin) == GPIO_PIN_SET)
            {
                // Optionally add a small delay or timeout here
            }

            // 5. Short post-release delay for clean edge
            HAL_Delay(POST_RELEASE_DELAY_MS);

            return true; // Stable single press detected
        }
    }
    return false;
}
