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
float pi_w = 3.141592, pi_r;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
 
  FEE_WriteData(FEE_START_ADDRESS, &pi_w, sizeof(float));
  FEE_ReadData(FEE_START_ADDRESS, &pi_r, sizeof(float));
 
  while (1)
  {
      sprintf(buffer, "Pi_Read = %f\r\n", pi_r);
      CDC_Transmit_FS((uint8_t *)buffer, strlen(buffer));
      HAL_Delay(500);
  }
}
