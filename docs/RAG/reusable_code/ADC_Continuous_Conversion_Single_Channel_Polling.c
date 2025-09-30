/*
 * LAB Name: STM32 ADC Continuous-Conversion Mode (Single-Channel) - Polling
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
 
ADC_HandleTypeDef hadc1;
TIM_HandleTypeDef htim2;
uint16_t AD_RES = 0;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM2_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_TIM2_Init();
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  // Start ADC Conversion
  HAL_ADC_Start(&hadc1);
  while (1)
  {
      // Poll ADC1 Peripheral & TimeOut = 1mSec
      HAL_ADC_PollForConversion(&hadc1, 1);
      // Read The ADC Conversion Result & Map It To PWM DutyCycle
      AD_RES = HAL_ADC_GetValue(&hadc1);
      TIM2->CCR1 = (AD_RES<<4);
      HAL_Delay(1);
  }
}
