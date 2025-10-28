/**
 * @file UART_Receive_Unknown_Length_Idle_Line_Detection_DMA.c
 * @brief Uses DMA in Circular Mode with Idle Line Detection (IDLE) Interrupt
 * to receive data of unknown length over USART1.
 */

#include "hal_lib.h"

extern UART_HandleTypeDef huart1; // UART handle from hal_usart.c
extern DMA_HandleTypeDef hdma_usart1_rx; // DMA handle from UART_DMA_Recieve.c

#define UART_RX_BUFFER_SIZE 256
volatile uint8_t rx_dma_buffer[UART_RX_BUFFER_SIZE];
volatile uint16_t received_length = 0;

/**
 * @brief Configures USART1 for DMA circular mode and enables the IDLE line interrupt.
 */
HAL_StatusTypeDef UART_Init_IDLE_DMA(void)
{
    // 1. Ensure DMA is initialized (with Circular Mode enabled for Rx DMA handle)
    // You would need to change DMA_NORMAL to DMA_CIRCULAR in UART_DMA_Rx_Init for this to work.

    // 2. Start reception in DMA Circular mode
    if (HAL_UART_Receive_DMA(&huart1, (uint8_t*)rx_dma_buffer, UART_RX_BUFFER_SIZE) != HAL_OK)
    {
        return HAL_ERROR;
    }

    // 3. Enable the Idle Line Detection Interrupt
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE);

    // 4. Ensure UART Interrupt is enabled in NVIC for the IDLE IRQ
    // HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
    // HAL_NVIC_EnableIRQ(USART1_IRQn);

    return HAL_OK;
}

/**
 * @brief Reads the number of bytes received during the last IDLE event.
 *
 * @return uint16_t The number of bytes received.
 */
uint16_t UART_Get_Received_Length(void)
{
    return received_length;
}

/**
 * @brief Processes the IDLE line detection. Should be called inside USART1_IRQHandler.
 *
 * @param huart Pointer to the UART handle structure.
 */
void UART_IDLE_Line_Handler(UART_HandleTypeDef *huart)
{
    if (__HAL_UART_GET_FLAG(huart, UART_FLAG_IDLE) != RESET)
    {
        __HAL_UART_CLEAR_IDLEFLAG(huart);

        // 1. Calculate received data length
        // This is done by subtracting the remaining transfer count from the buffer size.
        received_length = UART_RX_BUFFER_SIZE - (uint16_t)hdma_usart1_rx.Instance->CNDTR;

        // 2. Stop DMA
        HAL_UART_DMAStop(huart);

        // 3. Process data (e.g., copy from rx_dma_buffer[0] up to received_length)
        // ...

        // 4. Restart DMA for next reception
        HAL_UART_Receive_DMA(huart, (uint8_t*)rx_dma_buffer, UART_RX_BUFFER_SIZE);

        // Example: Toggle LED3 (PB3) to confirm frame reception
        HAL_GPIO_TogglePin(LED_GPIO_PORT, LED3_PIN);
    }
}
