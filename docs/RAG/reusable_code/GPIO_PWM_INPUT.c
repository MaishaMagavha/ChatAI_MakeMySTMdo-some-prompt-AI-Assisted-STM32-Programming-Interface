/*
 * LAB Name: STM32 PWM Input (Combined Channels) Mode Example
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
 
#define F_CLK  72000000UL
 
TIM_HandleTypeDef htim2;
uint32_t Frequency, CycleTime = 0;
float Duty = 0.0;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_TIM2_Init();
 
  HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1); // Signal Input Channel (Main)
  HAL_TIM_IC_Start(&htim2, TIM_CHANNEL_2);    // Secondary Channel
 
  while (1)
  {
 
  }
}
 
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2)
    {
        CycleTime = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
        if (CycleTime != 0)
        {
            Duty = (HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2) *100.0)/CycleTime;
            Frequency = (F_CLK/CycleTime);
        }
    }
}
