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
  GPIOB->CRL |= GPIO_CRL_MODE0;       // Set Pin B0 As Output With High-Frequency Speed (Mode0[1:0]=11)
  GPIOB->CRL &= ~(GPIO_CRL_CNF0);     // Set Pin B0 Output Mode To Push-Pull (CNF0[1:0]=00)
 
  // Configure GPIO Pin PB1 As Input Pin with Pull-up Resistor
  GPIOB->CRL &= ~(GPIO_CRL_MODE1); // Clear Mode bits to configure as input (Mode1[1:0]=00)
  GPIOB->CRL &= ~(GPIO_CRL_CNF1);  // Clear CNF1[1:0] bits
  GPIOB->CRL |= GPIO_CRL_CNF1_1;   // Set CNF1[1] to configure as input with pull-up/pull-down (CNF1[1:0]=10)
  GPIOB->ODR |= GPIO_ODR_ODR1;     // Set ODR1 to enable pull-up resistor [ pull-down would be GPIOB->ODR &= ~(GPIO_ODR_ODR1) ]
 
  while (1)
  {
    // Read the state of Pin B1
    if (GPIOB->IDR & GPIO_IDR_IDR1){
      // Input Pin B1 is HIGH
      GPIOB->BSRR = GPIO_BSRR_BS0; // Set Pin B0 (HIGH)
    }
    else{
      // Input Pin B1 is LOW
      GPIOB->BSRR = GPIO_BSRR_BR0; // Clear Pin B0 (LOW)
    }
  }
}
