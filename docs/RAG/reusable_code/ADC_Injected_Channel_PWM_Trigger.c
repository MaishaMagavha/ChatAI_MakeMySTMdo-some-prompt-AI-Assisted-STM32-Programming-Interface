/*
 * LAB Name: STM32 ADC Injected Channel Example (R_Shunt Load Current Measurement)
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
#include <stdio.h>
 
ADC_HandleTypeDef hadc1;
TIM_HandleTypeDef htim2;
UART_HandleTypeDef huart1;
char UART1_TxBuffer[30];
volatile uint16_t InjADC_Reading = 0;
uint16_t AD_RES = 0;
float I_dc = 0.0;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM2_Init(void);
static void MX_USART1_UART_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_TIM2_Init();
  MX_USART1_UART_Init();
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2); // Start PWM: TIM2 (CH2)
  HAL_TIM_OC_Start(&htim2, TIM_CHANNEL_1);  // Start Output Compare (CH1)
  TIM2->CCR1 = 1; // Set The OC1 Trigger Point To The Middle of The PWM Waveform
  HAL_ADC_Start(&hadc1); // Start ADC Conversion (Regular Channel, Continuous Mode, Polling)
  HAL_ADCEx_InjectedStart_IT(&hadc1); // Start ADC Conversion (Injected Channel, Tim2-PWM-Triggered, Interrupt Mode)
  while (1)
  {
      HAL_ADC_PollForConversion(&hadc1, 1); // Poll ADC1 Peripheral & TimeOut = 1mSec
      AD_RES = HAL_ADC_GetValue(&hadc1); // Read The ADC Regular Channel (CH7)
      TIM2->CCR2 = AD_RES; // Update PWM DutyCycle Using ADC Value (Potentiometer On CH7)
      I_dc = ((InjADC_Reading*3.30)/4.095); // Convert The Injected ADC Channel Reading To I_dc
      sprintf(UART1_TxBuffer, "I_dc = %f mA\r\n", I_dc); // Print The Current Measurement To Serial Port
      HAL_UART_Transmit(&huart1, (uint8_t*)UART1_TxBuffer, sizeof(UART1_TxBuffer), 10);
      HAL_Delay(1);
  }
}
 
void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET); // Toggle This Pin To Check The ADC Trigger Time On DSO
    InjADC_Reading = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_1); // Read The Injected Channel Result
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
}
