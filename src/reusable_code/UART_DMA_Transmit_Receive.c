/**
 * @file UART_DMA_Transmit_Receive.c
 * @brief Provides simultaneous non-blocking transmit and receive over USART1 using DMA.
 */

#include "hal_lib.h"

extern UART_HandleTypeDef huart1; // UART handle from hal_usart.c
DMA_HandleTypeDef hdma_usart1_tx; // Dedicated DMA Tx handle
// hdma_usart1_rx is defined in UART_DMA_Recieve.c

/**
 * @brief Initializes the DMA channel for USART1 Tx.
 */
static void UART_DMA_Tx_Init(void)
{
    // 1. DMA controller clock enable
    __HAL_RCC_DMA1_CLK_ENABLE(); // Assuming DMA1 is used

    // 2. Configure DMA handle
    hdma_usart1_tx.Instance = DMA1_Channel4; // Example: use DMA1 Channel 4 for USART1 Tx
    hdma_usart1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart1_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_tx.Init.Mode = DMA_NORMAL;
    hdma_usart1_tx.Init.Priority = DMA_PRIORITY_LOW;

    HAL_DMA_Init(&hdma_usart1_tx);

    // 3. Link DMA handle to UART handle
    __HAL_LINKDMA(&huart1, hdmatx, hdma_usart1_tx);
}

/**
 * @brief Starts non-blocking USART1 transmit and receive using DMA.
 *
 * @param pTxData Pointer to the transmit buffer.
 * @param TxSize Amount of data to transmit.
 * @param pRxData Pointer to the receive buffer.
 * @param RxSize Amount of data to receive.
 * @return HAL_StatusTypeDef Status of the initiation.
 */
HAL_StatusTypeDef UART_DMA_Transmit_Receive_Start(uint8_t *pTxData, uint16_t TxSize,
                                                  uint8_t *pRxData, uint16_t RxSize)
{
    HAL_StatusTypeDef status;

    // 1. Initialize DMA channels
    UART_DMA_Tx_Init();
    // UART_DMA_Rx_Init(); // Assuming this is called from UART_DMA_Recieve.c

    // 2. Start reception first
    status = HAL_UART_Receive_DMA(&huart1, pRxData, RxSize);
    if (status != HAL_OK) return status;

    // 3. Start transmission
    return HAL_UART_Transmit_DMA(&huart1, pTxData, TxSize);
}
