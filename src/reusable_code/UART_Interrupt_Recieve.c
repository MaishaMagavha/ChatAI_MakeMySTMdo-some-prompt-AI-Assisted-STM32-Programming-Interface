/**
 * @file UART_Interrupt_Recieve.c
 * @brief Provides non-blocking data reception over USART1 using Interrupts.
 *
 * This file wraps the interrupt receive initiation and provides the HAL callback.
 */

#include "hal_lib.h"

extern UART_HandleTypeDef huart1; // UART handle from hal_usart.c
volatile bool RxCompleteFlag = false;

/**
 * @brief Starts non-blocking USART1 reception using Interrupts.
 *
 * @param pRxData Pointer to the receive buffer.
 * @param Size Amount of data in bytes.
 * @return HAL_StatusTypeDef Status of the initiation.
 */
HAL_StatusTypeDef UART_Interrupt_Receive_Start(uint8_t *pRxData, uint16_t Size)
{
    // 1. Ensure UART Interrupt is enabled in NVIC
    // HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
    // HAL_NVIC_EnableIRQ(USART1_IRQn);

    RxCompleteFlag = false;
    return HAL_UART_Receive_IT(&huart1, pRxData, Size);
}

/**
 * @brief UART Reception complete callback function.
 *
 * This function is called by the HAL after the expected number of bytes is received.
 * @param huart Pointer to the UART handle structure.
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        RxCompleteFlag = true;
        // Example: Toggle LED2 (PB2) to indicate successful reception
        HAL_GPIO_TogglePin(LED_GPIO_PORT, LED2_PIN);
    }
}
