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
 
char buffer[60];
int32_t LongInteger_W = 123456789, LongInteger_R;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
 
  FEE_WriteData(FEE_START_ADDRESS, &LongInteger_W, sizeof(int32_t));
  FEE_ReadData(FEE_START_ADDRESS, &LongInteger_R, sizeof(int32_t));
 
  while (1)
  {
      sprintf(buffer, "Read = %ld\r\n", LongInteger_R);
      CDC_Transmit_FS((uint8_t *)buffer, strlen(buffer));
      HAL_Delay(500);
  }
}
