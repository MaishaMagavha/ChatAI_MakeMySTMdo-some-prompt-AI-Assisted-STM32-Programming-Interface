/*
 * LAB Name: STM32 3-Phase PWM (Edge-Aligned) Example
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
 
TIM_HandleTypeDef htim1;
 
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
/*In the auto-generated MX_TIM1_Init() function, I’ve modified the initialization pulse values using the following numbers:

sConfigOC.Pulse = 900;  // For PWM CH1
sConfigOC.Pulse = 1800;  // For PWM CH2
sConfigOC.Pulse = 2700; // For PWM CH3  */

