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
 
char PassWord_W[9] = {"ABC123xyz"};
char PassWord_R[9];
char buffer[60];
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
 
  FEE_Write(FEE_START_ADDRESS, (uint16_t*)PassWord_W, sizeof(char)*9);
  FEE_Read(FEE_START_ADDRESS, (uint16_t*)PassWord_R, sizeof(char)*9);
 
  while (1)
  {
      sprintf(buffer, "Read= %s\r\n", PassWord_R);
      CDC_Transmit_FS((uint8_t *)buffer, strlen(buffer));
      HAL_Delay(500);
  }
}
