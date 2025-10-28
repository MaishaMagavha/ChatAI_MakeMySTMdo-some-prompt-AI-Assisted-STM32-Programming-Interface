/**
 * @file SPI_Master_Tx.c
 * @brief Implementation for SPI1 Master Transmit (Tx) only.
 *
 * Provides a dedicated function for transmit-only operations, leveraging
 * the initialization from hal_spi.c.
 */

#include "hal_lib.h"

extern SPI_HandleTypeDef hspi1; // SPI handle from hal_spi.c

/**
 * @brief Transmits data over SPI1 in blocking mode (Tx-only).
 *
 * @param pTxData Pointer to the transmit buffer.
 * @param Size Amount of data in bytes.
 * @param Timeout Timeout value in ms.
 * @return HAL_StatusTypeDef The status of the transfer.
 */
HAL_StatusTypeDef SPI_Master_Transmit_Polling(uint8_t *pTxData, uint16_t Size, uint32_t Timeout)
{
    HAL_StatusTypeDef status;

    // 1. Activate Chip Select (NSS low)
    HAL_GPIO_WritePin(SPI1_NSS_PORT, SPI1_NSS_PIN, GPIO_PIN_RESET);

    // 2. Perform transmit only
    status = HAL_SPI_Transmit(&hspi1, pTxData, Size, Timeout);

    // 3. Deactivate Chip Select (NSS high)
    HAL_GPIO_WritePin(SPI1_NSS_PORT, SPI1_NSS_PIN, GPIO_PIN_SET);

    return status;
}
