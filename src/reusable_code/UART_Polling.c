/**
 * @file UART_Polling.c
 * @brief Provides basic blocking (polling) functions for USART1 transmit and receive.
 *
 * This uses the core functions defined in hal_usart.c.
 */

#include "hal_lib.h"

extern UART_HandleTypeDef huart1; // UART handle from hal_usart.c

/**
 * @brief Transmits data via USART1 in blocking/polling mode.
 */
HAL_StatusTypeDef UART_Polling_Transmit(uint8_t *pData, uint16_t Size)
{
    return HAL_UART_Transmit(&huart1, pData, Size, HAL_MAX_DELAY);
}

/**
 * @brief Receives data via USART1 in blocking/polling mode.
 */
HAL_StatusTypeDef UART_Polling_Receive(uint8_t *pData, uint16_t Size)
{
    return HAL_UART_Receive(&huart1, pData, Size, HAL_MAX_DELAY);
}
