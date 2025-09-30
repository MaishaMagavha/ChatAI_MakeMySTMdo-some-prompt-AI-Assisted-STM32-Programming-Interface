/*
 * LAB Name: STM32 UART Single-Wire (Half-Duplex) TxRx Example
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
 
#define UART_RX_BUFFER_SIZE  40
#define UART_TX_BUFFER_SIZE  4
 
ADC_HandleTypeDef hadc1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
UART_HandleTypeDef huart1;
 
uint16_t i = 0, AD_RES[2];
ADC_ChannelConfTypeDef ADC_CH_Cfg = {0};
uint32_t ADC_Channels[2] = {ADC_CHANNEL_8, ADC_CHANNEL_9};
uint8_t UART1_RxBuffer[UART_RX_BUFFER_SIZE] = {0};
uint8_t UART1_TxBuffer[UART_TX_BUFFER_SIZE] = {0};
uint16_t RxDataLen = 0;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
static void MX_USART1_UART_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();
  HAL_TIM_Base_Start_IT(&htim2);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  HAL_HalfDuplex_EnableReceiver(&huart1);
  HAL_UARTEx_ReceiveToIdle_IT(&huart1, UART1_RxBuffer, UART_RX_BUFFER_SIZE);
  ADC_CH_Cfg.Rank =  ADC_REGULAR_RANK_1;
  ADC_CH_Cfg.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
 
  while (1)
  {
      for(i=0; i<2; i++) // Read The Potentiometers
      {
          ADC_CH_Cfg.Channel = ADC_Channels[i];         // Select The ADC Channel [i]
          HAL_ADC_ConfigChannel(&hadc1, &ADC_CH_Cfg);   // Configure The Selected ADC Channel
          HAL_ADC_Start(&hadc1);                        // Start ADC Conversion @ Selected Channel
          HAL_ADC_PollForConversion(&hadc1, 1);         // Poll The ADC Channel With TimeOut = 1mSec
          AD_RES[i] = (HAL_ADC_GetValue(&hadc1) << 4);  // Read The ADC Conversion Result
      }
      HAL_Delay(1);
  }
}
 
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
    if(htim->Instance == TIM2)
    {
        // Pack The ADC Results into UART1_TxBuffer & Send it Over UART
        UART1_TxBuffer[0] = (uint8_t)(AD_RES[0] & 0xFF);         // Lower byte of AD_RES[0]
        UART1_TxBuffer[1] = (uint8_t)((AD_RES[0] >> 8) & 0xFF);  // Upper byte of AD_RES[0]
        UART1_TxBuffer[2] = (uint8_t)(AD_RES[1] & 0xFF);         // Lower byte of AD_RES[1]
        UART1_TxBuffer[3] = (uint8_t)((AD_RES[1] >> 8) & 0xFF);  // Upper byte of AD_RES[1]
        HAL_HalfDuplex_EnableTransmitter(&huart1);
        HAL_UART_Transmit(&huart1, UART1_TxBuffer, UART_TX_BUFFER_SIZE, 1000);
        // Switch Back To Receiver Mode
        HAL_HalfDuplex_EnableReceiver(&huart1);
    }
}
 
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    RxDataLen = Size;
    // Process The Received Data & Update PWM Outputs
    if(RxDataLen == UART_TX_BUFFER_SIZE)
    {
        TIM3->CCR1 = (uint16_t)UART1_RxBuffer[0] | ((uint16_t)UART1_RxBuffer[1] << 8);
        TIM3->CCR2 = (uint16_t)UART1_RxBuffer[2] | ((uint16_t)UART1_RxBuffer[3] << 8);
    }
    // Re-Start The Receive Operation Again
    HAL_UARTEx_ReceiveToIdle_IT(&huart1, UART1_RxBuffer, UART_RX_BUFFER_SIZE);
}
