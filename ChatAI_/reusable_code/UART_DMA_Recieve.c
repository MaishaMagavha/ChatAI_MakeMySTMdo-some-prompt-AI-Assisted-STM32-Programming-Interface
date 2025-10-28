/**
 * @file UART_DMA_Recieve.c
 * @brief Provides non-blocking data reception over USART1 using DMA.
 */

#include "hal_lib.h"

extern UART_HandleTypeDef huart1; // UART handle from hal_usart.c
DMA_HandleTypeDef hdma_usart1_rx; // Dedicated DMA Rx handle

/**
 * @brief Initializes the DMA channel for USART1 Rx.
 */
static void UART_DMA_Rx_Init(void)
{
    // 1. DMA controller clock enable
    __HAL_RCC_DMA1_CLK_ENABLE(); // Assuming DMA1 is used

    // 2. Configure DMA handle
    hdma_usart1_rx.Instance = DMA1_Channel5; // Example: use DMA1 Channel 5 for USART1 Rx
    hdma_usart1_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart1_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_rx.Init.Mode = DMA_NORMAL;
    hdma_usart1_rx.Init.Priority = DMA_PRIORITY_LOW;

    HAL_DMA_Init(&hdma_usart1_rx);

    // 3. Link DMA handle to UART handle
    __HAL_LINKDMA(&huart1, hdmarx, hdma_usart1_rx);

    // 4. DMA Interrupt settings (User must enable DMA1_Channel5_IRQn in NVIC)
}

/**
 * @brief Starts non-blocking USART1 reception using DMA.
 *
 * @param pRxData Pointer to the receive buffer.
 * @param Size Amount of data in bytes.
 * @return HAL_StatusTypeDef Status of the initiation.
 */
HAL_StatusTypeDef UART_DMA_Receive_Start(uint8_t *pRxData, uint16_t Size)
{
    // 1. Initialize DMA first
    UART_DMA_Rx_Init();

    // 2. Start reception in DMA mode
    return HAL_UART_Receive_DMA(&huart1, pRxData, Size);
}
