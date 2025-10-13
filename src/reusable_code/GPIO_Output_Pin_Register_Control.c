/**
 * @file GPIO_Output_Pin_Register_Control.c
 * @brief Controls the state of an output pin by directly manipulating the
 * Bit Set/Reset Register (BSRR), which is atomic and faster than HAL_GPIO_WritePin.
 *
 * The BSRR register allows setting a bit by writing to the lower half
 * and resetting a bit by writing to the upper half, achieving atomic RMW.
 */

#include "hal_lib.h"

/**
 * @brief Sets the state of a specified output pin by direct register access (BSRR).
 *
 * @param GPIOx Pointer to the GPIO Port structure (e.g., GPIOB).
 * @param GPIO_Pin The pin mask (e.g., LED0_PIN or GPIO_PIN_0).
 * @param state The desired state (GPIO_PIN_SET for ON, GPIO_PIN_RESET for OFF).
 */
void GPIO_Output_Write_DirectRegisterAccess(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, GPIO_PinState state)
{
    if (state == GPIO_PIN_SET)
    {
        // Write to the BSRR lower half (BSy) to set the pin
        GPIOx->BSRR = GPIO_Pin;
    }
    else
    {
        // Write to the BSRR upper half (BRy) to reset the pin
        GPIOx->BSRR = (uint32_t)GPIO_Pin << 16U;
    }
}

/**
 * @brief Example wrapper to turn LED0 (PB0) ON/OFF.
 */
void Write_LED0_DRA(GPIO_PinState state)
{
    // LED_GPIO_PORT is GPIOB, LED0_PIN is GPIO_PIN_0
    GPIO_Output_Write_DirectRegisterAccess(LED_GPIO_PORT, LED0_PIN, state);
}
