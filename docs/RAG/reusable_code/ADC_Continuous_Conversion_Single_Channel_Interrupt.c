/*
 * LAB Name: STM32 ADC Continuous-Conversion Mode (Single-Channel) - Interrupt
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
 
ADC_HandleTypeDef hadc1;
TIM_HandleTypeDef htim2;
volatile uint16_t AD_RES = 0;
 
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
  // Start ADC Conversion (Interrupt Mode)
  HAL_ADC_Start_IT(&hadc1);
  while (1)
  {
      // Nothing To Do!
  }
}
 
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    // Read & Update The ADC Result
    AD_RES = HAL_ADC_GetValue(&hadc1);
    // Map It To PWM DutyCycle & Write it To The CCRx Register
    TIM2->CCR1 = (AD_RES<<4);
}
