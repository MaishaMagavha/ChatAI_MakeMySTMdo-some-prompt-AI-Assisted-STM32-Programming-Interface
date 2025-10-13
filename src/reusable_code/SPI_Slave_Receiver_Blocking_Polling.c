/**
 * @file SPI_Slave_Receiver_Polling_Mode.c
 * @brief Configures SPI1 as Slave and receives data using blocking (Polling) mode.
 */

#include "hal_lib.h"

// Note: For this example, we redefine the handle for Slave mode config clarity.
SPI_HandleTypeDef hspi1_slave;

/**
 * @brief Initializes SPI1 as Slave receiver in polling mode.
 *
 * Pins: PA5(SCK), PA6(MISO), PA7(MOSI), PA4(NSS)
 * @return HAL_StatusTypeDef Status of the initialization.
 */
HAL_StatusTypeDef SPI_Init_Slave_Polling(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 1. Enable Clocks (SPI1, GPIOA) and Configure GPIO (AF mode)
    // Same GPIO config as master, but NSS is set to Hardware Input
    __HAL_RCC_SPI1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitStruct.Pin = GPIO_PIN_5 | GPIO_PIN_7 | GPIO_PIN_4; // SCK, MOSI, NSS
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // MISO (PA6) should be configured as floating input or AF input
    GPIO_InitStruct.Pin = GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT; // Or GPIO_MODE_AF_PP if using Full Duplex
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 2. Configure SPI as Slave
    hspi1_slave.Instance = SPI1;
    hspi1_slave.Init.Mode = SPI_MODE_SLAVE;
    hspi1_slave.Init.Direction = SPI_DIRECTION_2LINES_RXONLY; // Receive only
    hspi1_slave.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi1_slave.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi1_slave.Init.CLKPhase = SPI_PHASE_1EDGE;
    hspi1_slave.Init.NSS = SPI_NSS_HARD_INPUT; // Hardware NSS control
    hspi1_slave.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2; // Irrelevant in Slave mode
    hspi1_slave.Init.FirstBit = SPI_FIRSTBIT_MSB;

    return HAL_SPI_Init(&hspi1_slave);
}

/**
 * @brief Receives data over SPI1 in blocking mode (Rx-only).
 *
 * @param pRxData Pointer to the receive buffer.
 * @param Size Amount of data in bytes.
 * @param Timeout Timeout value in ms.
 * @return HAL_StatusTypeDef The status of the transfer.
 */
HAL_StatusTypeDef SPI_Slave_Receive_Polling(uint8_t *pRxData, uint16_t Size, uint32_t Timeout)
{
    return HAL_SPI_Receive(&hspi1_slave, pRxData, Size, Timeout);
}
