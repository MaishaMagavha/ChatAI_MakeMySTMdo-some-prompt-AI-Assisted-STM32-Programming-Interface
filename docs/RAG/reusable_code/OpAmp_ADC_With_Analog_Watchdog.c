/*
 * LAB Name: STM32 OpAmp PGA + ADC + Analog Watchdog Example
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
 
ADC_HandleTypeDef hadc1;
OPAMP_HandleTypeDef hopamp1;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_OPAMP1_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_OPAMP1_Init();
  HAL_OPAMP_Start(&hopamp1);
 
  while (1)
  {
      HAL_ADC_Start(&hadc1);
      if(HAL_ADC_PollForEvent(&hadc1, ADC_AWD1_EVENT, 1) != HAL_TIMEOUT)
      {
          HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, 1);
      }
      else
      {
          HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, 0);
      }
  }
}
