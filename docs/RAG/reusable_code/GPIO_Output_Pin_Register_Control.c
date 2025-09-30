/*
 * LAB Name: STM32 GPIO Direct Register Access
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
 
void SystemClock_Config(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  // Configure GPIO Pin PB0 As Output Pin
  RCC->APB2ENR |= RCC_APB2ENR_IOPBEN; // Enable GPIOB Clock
  GPIOB->CRL |= GPIO_CRL_MODE0; // Set Pin B0 As Output With High-Frequency Speed (Mode0[1:0]=11)
  GPIOB->CRL &= ~(GPIO_CRL_CNF0); // Set Pin B0 Output Mode To Push-Pull (CNF0[1:0]=00)
 
  while (1)
  {
    GPIOB->BSRR = GPIO_BSRR_BS0; // Set Pin B0 (HIGH)
    HAL_Delay(100);
    GPIOB->BSRR = GPIO_BSRR_BR0; // Clear Pin B0 (LOW)
    HAL_Delay(100);
  }
}
