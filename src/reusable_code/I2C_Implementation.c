/**
 * @file hal_i2c.c
 * @brief Implementation for I2C1 peripheral communication.
 *
 * This file initializes I2C1 using the specified pins (PB8/SCL, PB9/SDA)
 * and provides blocking functions for transmitting and receiving data.
 */

#include "hal_lib.h"

// Define I2C Handle structure instance
I2C_HandleTypeDef hi2c1;

/**
 * @brief Initializes the I2C1 peripheral and its associated GPIO pins.
 *
 * Pins:
 * - I2C1_SCL: PB8 (Alternate Function)
 * - I2C1_SDA: PB9 (Alternate Function)
 *
 * @return HAL_StatusTypeDef The status of the initialization.
 */
HAL_StatusTypeDef HAL_I2C1_Init(void)
{
    // 1. I2C Peripheral clock enable
    __HAL_RCC_I2C1_CLK_ENABLE();

    // 2. GPIO Configuration for PB8 (SCL) and PB9 (SDA)
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // Enable GPIOB clock
    __HAL_RCC_GPIOB_CLK_ENABLE();

    // I2C1 SCL (PB8) and SDA (PB9) configuration
    GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;      // Alternate Function Open-Drain
    GPIO_InitStruct.Pull = GPIO_PULLUP;          // Pull-up resistor for Open-Drain
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    // Assuming AF4 for I2C1 on PB8 and PB9 (common for STM32F3)
    GPIO_InitStruct.Alternate = GPIO_AF4_I2C1;

    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 3. I2C Peripheral Initialization
    hi2c1.Instance = I2C1;
    // Arbitrary timing chosen for 100 kHz (Standard Mode), adjust for your clock source and speed.
    // This value is typical for 100kHz on many STM32F3 configurations.
    hi2c1.Init.Timing = 0x109094E6; 
    hi2c1.Init.OwnAddress1 = 0;
    hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c1.Init.OwnAddress2 = 0;
    hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
    hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;

    return HAL_I2C_Init(&hi2c1);
}

/**
 * @brief Transmits data to an I2C slave device in blocking mode.
 *
 * @param DevAddress The 7-bit slave address (unshifted).
 * @param pData Pointer to the buffer containing data to be transmitted.
 * @param Size Amount of data in bytes to be sent.
 * @param Timeout Timeout value in ms.
 * @return HAL_StatusTypeDef The status of the transmission.
 */
HAL_StatusTypeDef HAL_I2C1_Write(uint16_t DevAddress, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    // DevAddress must be left-shifted by 1 bit for the HAL functions (7-bit address)
    return HAL_I2C_Master_Transmit(&hi2c1, DevAddress << 1, pData, Size, Timeout);
}

/**
 * @brief Receives data from an I2C slave device in blocking mode.
 *
 * @param DevAddress The 7-bit slave address (unshifted).
 * @param pData Pointer to the buffer where received data will be stored.
 * @param Size Amount of data in bytes to be received.
 * @param Timeout Timeout value in ms.
 * @return HAL_StatusTypeDef The status of the reception.
 */
HAL_StatusTypeDef HAL_I2C1_Read(uint16_t DevAddress, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    // DevAddress must be left-shifted by 1 bit for the HAL functions (7-bit address)
    return HAL_I2C_Master_Receive(&hi2c1, DevAddress << 1, pData, Size, Timeout);
}
