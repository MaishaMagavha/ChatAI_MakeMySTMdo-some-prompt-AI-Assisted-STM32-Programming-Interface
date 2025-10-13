/**
 * @file ReadWrite_string_EEPROM.c
 * @brief Functions for reading and writing a null-terminated C string to I2C EEPROM.
 *
 * This leverages the I2C EEPROM Memory functions defined in hal_usart_extra.c.
 */

#include "hal_lib.h"

/**
 * @brief Writes a string to the I2C EEPROM.
 *
 * @param MemAddress The memory address inside the EEPROM to start writing.
 * @param str Pointer to the C string (null-terminated).
 * @return HAL_StatusTypeDef The status of the operation.
 */
HAL_StatusTypeDef EEPROM_Write_String(uint16_t MemAddress, const char *str)
{
    // The length of the string, including the null terminator
    size_t len = strlen(str) + 1;

    // Cast const char* to uint8_t* (safe for data transfer)
    return HAL_I2C_EEPROM_Write(MemAddress, (uint8_t*)str, (uint16_t)len);
}

/**
 * @brief Reads a string from the I2C EEPROM.
 *
 * Note: Assumes the memory address contains a null-terminated string.
 * This is an example; robust implementation requires reading until the null byte.
 *
 * @param MemAddress The memory address inside the EEPROM to start reading.
 * @param buffer Pointer to the destination buffer.
 * @param max_len The maximum length to read (including null terminator).
 * @return HAL_StatusTypeDef The status of the operation.
 */
HAL_StatusTypeDef EEPROM_Read_String(uint16_t MemAddress, char *buffer, uint16_t max_len)
{
    // Read the maximum expected block of data
    HAL_StatusTypeDef status = HAL_I2C_EEPROM_Read(MemAddress, (uint8_t*)buffer, max_len);

    if (status == HAL_OK)
    {
        // Ensure the buffer is null-terminated, even if max_len was reached
        buffer[max_len - 1] = '\0';
    }

    return status;
}
