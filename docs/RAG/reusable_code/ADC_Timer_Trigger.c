/*
 * LAB Name: STM32 ADC Timer Trigger Example (Regular Channel, Single-Conv, Interrupt)
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
 
ADC_HandleTypeDef hadc1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
uint16_t AD_RES = 0;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1); // Start PWM: TIM2 (CH1)
  HAL_TIM_Base_Start(&htim3); // Start Timer3 (Trigger Source For ADC1)
  HAL_ADC_Start_IT(&hadc1); // Start ADC Conversion
 
  while (1)
  {
      TIM2->CCR1 = (AD_RES<<4); // Update The PWM Duty Cycle With Latest ADC Conversion Result
  }
}
 
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    AD_RES = HAL_ADC_GetValue(&hadc1); // Read & Update The ADC Result
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0); // Toggle Interrupt Rate Indicator Pin
}
