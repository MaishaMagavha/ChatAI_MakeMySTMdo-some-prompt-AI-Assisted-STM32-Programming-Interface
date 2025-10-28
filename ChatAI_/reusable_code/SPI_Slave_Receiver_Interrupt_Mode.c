/**
 * @file SPI_Slave_Receiver_Interrupt_Mode.c
 * @brief Configures SPI1 as Slave and receives data using Interrupts (non-blocking).
 */

#include "hal_lib.h"

extern SPI_HandleTypeDef hspi1_slave; // Slave handle from SPI_Slave_Receiver_Polling_Mode.c

/**
 * @brief Starts non-blocking SPI Slave reception using Interrupts.
 *
 * @param pRxData Pointer to the receive buffer.
 * @param Size Amount of data in bytes.
 * @return HAL_StatusTypeDef Status of the initiation.
 */
HAL_StatusTypeDef SPI_Slave_Receive_Interrupt(uint8_t *pRxData, uint16_t Size)
{
    // 1. Ensure SPI Slave is initialized (e.g., SPI_Init_Slave_Polling())

    // 2. Enable SPI Interrupt (NVIC)
    // User must enable SPI1_IRQn in NVIC and implement the handler.
    // HAL_NVIC_SetPriority(SPI1_IRQn, 0, 0);
    // HAL_NVIC_EnableIRQ(SPI1_IRQn);

    // 3. Start reception in Interrupt mode
    return HAL_SPI_Receive_IT(&hspi1_slave, pRxData, Size);
}

/**
 * @brief SPI reception complete callback function.
 *
 * This function is called by the HAL after the expected number of bytes is received.
 * @param hspi Pointer to the SPI handle structure.
 */
void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        // Example: Toggle LED1 (PB1) to confirm successful data reception
        HAL_GPIO_TogglePin(LED_GPIO_PORT, LED1_PIN);
    }
}
