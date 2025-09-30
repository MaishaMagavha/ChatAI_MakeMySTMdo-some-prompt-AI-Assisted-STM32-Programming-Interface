/*
 * LAB Name: STM32 ADC Multi-Channel Without DMA
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
 
ADC_HandleTypeDef hadc1;
TIM_HandleTypeDef htim2;
uint16_t i = 0, AD_RES[4];
ADC_ChannelConfTypeDef ADC_CH_Cfg = {0};
uint32_t ADC_Channels[4] = {ADC_CHANNEL_6, ADC_CHANNEL_7, ADC_CHANNEL_8, ADC_CHANNEL_9};
 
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
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);
 
  ADC_CH_Cfg.Rank =  ADC_REGULAR_RANK_1;
  ADC_CH_Cfg.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
 
  while (1)
  {
    for(i=0; i<4; i++)
    {
        ADC_CH_Cfg.Channel = ADC_Channels[i];        // Select The ADC Channel [i]
        HAL_ADC_ConfigChannel(&hadc1, &ADC_CH_Cfg); // Configure The Selected ADC Channel
        HAL_ADC_Start(&hadc1);                         // Start ADC Conversion @ Selected Channel
        HAL_ADC_PollForConversion(&hadc1, 1);         // Poll The ADC Channel With TimeOut = 1mSec
        AD_RES[i] = HAL_ADC_GetValue(&hadc1);         // Read The ADC Conversion Result
    }
    TIM2->CCR1 = (AD_RES[0]<<4); // Map The ADC_RES1 To PWM1 DutyCycle
    TIM2->CCR2 = (AD_RES[1]<<4); // Map The ADC_RES2 To PWM2 DutyCycle
    TIM2->CCR3 = (AD_RES[2]<<4); // Map The ADC_RES3 To PWM3 DutyCycle
    TIM2->CCR4 = (AD_RES[3]<<4); // Map The ADC_RES4 To PWM4 DutyCycle
    HAL_Delay(1);
  }
}
