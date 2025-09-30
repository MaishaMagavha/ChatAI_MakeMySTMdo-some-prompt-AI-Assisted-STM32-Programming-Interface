/*
 * LAB Name: STM32 PWM Break Input Example
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
Note that I’ve enabled the break event interrupt to capture the external break fault and handle it inside the ISR callback handler function (if needed). However, the HAL_TIMEx_BreakCallback() function is left blank in my code example in case you need to put some logic operations inside.
*/


#include "main.h"
 
TIM_HandleTypeDef htim1;
uint8_t Break_Detected = 0;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM1_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_TIM1_Init();
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
 
  while (1)
  {
 
  }
}
 
void HAL_TIMEx_BreakCallback(TIM_HandleTypeDef* htim)
{
    if(htim->Instance == TIM1)
    {
        Break_Detected = 1;
        // Handle Break Event, If Needed!
    }
}
