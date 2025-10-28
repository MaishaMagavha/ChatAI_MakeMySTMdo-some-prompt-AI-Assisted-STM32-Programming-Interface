/**
 * @file ReadWrite_float_EEPROM.c
 * @brief Functions for reading and writing a standard 'float' (32-bit) to I2C EEPROM.
 */

#include "hal_lib.h"

/**
 * @brief Writes a float value to the I2C EEPROM.
 *
 * @param MemAddress The memory address inside the EEPROM to start writing.
 * @param value The float value to write.
 * @return HAL_StatusTypeDef The status of the operation.
 */
HAL_StatusTypeDef EEPROM_Write_Float(uint16_t MemAddress, float value)
{
    // Cast the float pointer to a byte pointer to write the raw memory representation
    uint8_t *pData = (uint8_t*)&value;
    return HAL_I2C_EEPROM_Write(MemAddress, pData, sizeof(float));
}

/**
 * @brief Reads a float value from the I2C EEPROM.
 *
 * @param MemAddress The memory address inside the EEPROM to start reading.
 * @param value_ptr Pointer to the float variable where the result will be stored.
 * @return HAL_StatusTypeDef The status of the operation.
 */
HAL_StatusTypeDef EEPROM_Read_Float(uint16_t MemAddress, float *value_ptr)
{
    // Cast the float pointer to a byte pointer to read into the raw memory space
    uint8_t *pData = (uint8_t*)value_ptr;
    return HAL_I2C_EEPROM_Read(MemAddress, pData, sizeof(float));
}
