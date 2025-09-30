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
 
float FloatArr_W[4] = {1.2345, 2.3456, 3.4567, 4.5678};
float FloatArr_R[4];
char buffer[60];
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
 
  FEE_Write(FEE_START_ADDRESS, (uint16_t*)FloatArr_W, sizeof(float)*4);
  FEE_Read(FEE_START_ADDRESS, (uint16_t*)FloatArr_R, sizeof(float)*4);
 
  while (1)
  {
      sprintf(buffer, "Read= %f, %f, %f, %f\r\n", FloatArr_R[0], FloatArr_R[1], FloatArr_R[2], FloatArr_R[3]);
      CDC_Transmit_FS((uint8_t *)buffer, strlen(buffer));
      HAL_Delay(500);
  }
}
