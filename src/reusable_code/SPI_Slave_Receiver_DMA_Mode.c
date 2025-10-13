/**
 * @file SPI_Slave_Receiver_DMA_Mode.c
 * @brief Configures SPI1 as Slave and receives data using DMA (non-blocking).
 */

#include "hal_lib.h"

extern SPI_HandleTypeDef hspi1_slave; // Slave handle from SPI_Slave_Receiver_Polling_Mode.c
DMA_HandleTypeDef hdma_spi1_rx; // Dedicated DMA Rx handle

/**
 * @brief Initializes the DMA channel for SPI1 Rx.
 */
static void SPI_DMA_Rx_Init(void)
{
    // 1. DMA controller clock enable
    __HAL_RCC_DMA1_CLK_ENABLE(); // Assuming DMA1 is used

    // 2. Configure DMA handle
    hdma_spi1_rx.Instance = DMA1_Channel2; // Example: use DMA1 Channel 2 for SPI1 Rx
    hdma_spi1_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_spi1_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_spi1_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_spi1_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_spi1_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_spi1_rx.Init.Mode = DMA_NORMAL;
    hdma_spi1_rx.Init.Priority = DMA_PRIORITY_LOW;

    HAL_DMA_Init(&hdma_spi1_rx);

    // 3. Link DMA handle to SPI handle
    __HAL_LINKDMA(&hspi1_slave, hdmarx, hdma_spi1_rx);

    // 4. DMA Interrupt settings
    // User must enable DMA1_Channel2_IRQn in NVIC and implement the handler.
}

/**
 * @brief Starts non-blocking SPI Slave reception using DMA.
 *
 * @param pRxData Pointer to the receive buffer.
 * @param Size Amount of data in bytes.
 * @return HAL_StatusTypeDef Status of the initiation.
 */
HAL_StatusTypeDef SPI_Slave_Receive_DMA(uint8_t *pRxData, uint16_t Size)
{
    // 1. Initialize DMA first
    SPI_DMA_Rx_Init();

    // 2. Ensure SPI Slave is initialized (e.g., SPI_Init_Slave_Polling())

    // 3. Start reception in DMA mode
    return HAL_SPI_Receive_DMA(&hspi1_slave, pRxData, Size);
}
