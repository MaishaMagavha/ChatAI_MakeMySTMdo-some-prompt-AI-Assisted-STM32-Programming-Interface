/**
 * @file UART_Receive_Unknown_Length_Idle_Line_Detection_Interrupt.c
 * @brief Uses Interrupt-driven reception with Idle Line Detection (IDLE) Interrupt
 * to receive data of unknown length over USART1.
 *
 * Note: This mode is generally less efficient than the DMA/IDLE approach.
 */

#include "hal_lib.h"

extern UART_HandleTypeDef huart1; // UART handle from hal_usart.c
#define UART_RX_BUFFER_SIZE_IT 256
volatile uint8_t rx_it_buffer[UART_RX_BUFFER_SIZE_IT];
volatile uint16_t rx_it_index = 0;

/**
 * @brief Configures USART1 for Byte-by-Byte Interrupt reception and IDLE line interrupt.
 */
HAL_StatusTypeDef UART_Init_IDLE_IT(void)
{
    // 1. Enable RIE (Receive Data Register Not Empty) and IDLE interrupts
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE);

    // 2. Ensure UART Interrupt is enabled in NVIC (USART1_IRQn)

    rx_it_index = 0;
    return HAL_OK;
}

/**
 * @brief Processes the RXNE (data received) and IDLE (frame end) interrupts.
 * Should be called inside USART1_IRQHandler.
 *
 * @param huart Pointer to the UART handle structure.
 */
void UART_IDLE_RXNE_Handler(UART_HandleTypeDef *huart)
{
    if (__HAL_UART_GET_FLAG(huart, UART_FLAG_RXNE) != RESET)
    {
        // RXNE: Data received (Read the data register to clear the flag)
        if (rx_it_index < UART_RX_BUFFER_SIZE_IT)
        {
            rx_it_buffer[rx_it_index++] = (uint8_t)(huart->Instance->RDR & 0xFF);
        }
        else
        {
            // Buffer overflow handling
        }
    }

    if (__HAL_UART_GET_FLAG(huart, UART_FLAG_IDLE) != RESET)
    {
        // IDLE: Frame complete (Clear the flag)
        __HAL_UART_CLEAR_IDLEFLAG(huart);

        // Frame received, length is rx_it_index
        // Example: Toggle LED4 (PB4) to confirm frame reception
        HAL_GPIO_TogglePin(LED_GPIO_PORT, LED4_PIN);

        // Reset index for next frame
        rx_it_index = 0;
    }
}
