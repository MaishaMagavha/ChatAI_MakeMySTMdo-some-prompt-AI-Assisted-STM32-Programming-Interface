/**
 * @file HAL_UART_Transmit.c
 * @brief Simple wrapper and documentation for the standard HAL_UART_Transmit function.
 *
 * This function provides blocking data transmission over USART1.
 */

#include "hal_lib.h"

extern UART_HandleTypeDef huart1; // UART handle from hal_usart.c

/**
 * @brief Transmits data via USART1 in blocking/polling mode.
 *
 * @param pData Pointer to the buffer containing data to be transmitted.
 * @param Size Amount of data in bytes to be sent.
 * @param Timeout Timeout value in ms.
 * @return HAL_StatusTypeDef The status of the transmission.
 */
HAL_StatusTypeDef HAL_UART_Transmit_Wrapper(uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    return HAL_UART_Transmit(&huart1, pData, Size, Timeout);
}
