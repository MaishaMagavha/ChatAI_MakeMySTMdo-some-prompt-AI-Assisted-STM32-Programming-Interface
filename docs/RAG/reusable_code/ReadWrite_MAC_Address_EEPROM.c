/*
 * LAB Name: STM32F103 FEE Demo
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
#include "usb_device.h"
#include "usbd_cdc_if.h"
#include "stdio.h"
#include "../../MIDWARE/FEE/FEE.h"
 
typedef struct {
    uint16_t octet[6];
} MACAddress;
 
MACAddress macAddress_W = {{0xA1, 0xB2, 0xC3, 0xD4, 0xE5, 0xF6}};
MACAddress macAddress_R;
char buffer[60];
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
void printMACAddress(MACAddress addr);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
  // Write MAC Address From macAddress_W To EEPROM
  FEE_Write(FEE_START_ADDRESS, macAddress_W.octet, sizeof(macAddress_W));
  // Read MAC Address From EEPROM into macAddress_R
  FEE_Read(FEE_START_ADDRESS, macAddress_R.octet, sizeof(macAddress_R));
 
  while (1)
  {
      // Print MAC Address After Read Completion
      printMACAddress(macAddress_R);
      HAL_Delay(500);
  }
}
 
void printMACAddress(MACAddress addr) {
    sprintf(buffer, "MAC Address: %02X:%02X:%02X:%02X:%02X:%02X\r\n", addr.octet[0], addr.octet[1], addr.octet[2], addr.octet[3], addr.octet[4], addr.octet[5]);
    CDC_Transmit_FS((uint8_t *)buffer, strlen(buffer));
}
