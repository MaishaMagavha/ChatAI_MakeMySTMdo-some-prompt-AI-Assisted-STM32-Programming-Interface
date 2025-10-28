/**
 * @file UART_Half_Duplex_Tx_Rx.c
 * @brief Configures USART1 for Half-Duplex (single-wire) communication,
 * alternating between Transmit and Receive modes.
 *
 * Pin: PA9 (USART1_TX) is used for both TX and RX.
 */

#include "hal_lib.h"

extern UART_HandleTypeDef huart1; // UART handle from hal_usart.c

/**
 * @brief Initializes USART1 for Half-Duplex communication.
 *
 * Pin PA9 (USART1_TX) is used as the single wire.
 * @param baud_rate The desired baud rate.
 * @return HAL_StatusTypeDef Status of the initialization.
 */
HAL_StatusTypeDef UART_Init_Half_Duplex(uint32_t baud_rate)
{
    HAL_StatusTypeDef status;
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 1. Enable Clocks
    __HAL_RCC_USART1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    // 2. Configure GPIO Pin PA9 as Alternate Function Open-Drain
    GPIO_InitStruct.Pin = GPIO_PIN_9; // Only TX pin used
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD; // Open Drain for Half-Duplex
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 3. Configure USART for Half Duplex
    huart1.Instance = USART1;
    huart1.Init.BaudRate = baud_rate;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX; // Both TX/RX enabled
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_HDSEL_INIT;
    huart1.AdvancedInit.HalfDuplexMode = UART_ADVFEATURE_HALF_DUPLEX_ENABLE; // Enable Half-Duplex mode

    status = HAL_UART_Init(&huart1);
    if (status != HAL_OK) return status;

    return HAL_OK;
}

/**
 * @brief Transmits data in Half-Duplex mode (blocking).
 */
HAL_StatusTypeDef UART_Half_Duplex_Transmit(uint8_t *pData, uint16_t Size)
{
    return HAL_UART_Transmit(&huart1, pData, Size, HAL_MAX_DELAY);
}

/**
 * @brief Receives data in Half-Duplex mode (blocking).
 */
HAL_StatusTypeDef UART_Half_Duplex_Receive(uint8_t *pData, uint16_t Size)
{
    return HAL_UART_Receive(&huart1, pData, Size, HAL_MAX_DELAY);
}
