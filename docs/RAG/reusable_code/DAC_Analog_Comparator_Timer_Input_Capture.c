/*
 * LAB Name: STM32 Analog Comparator + Timer Input Capture Example
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#include "main.h"
#include <stdio.h>
#include "../../ECUAL/I2C_LCD/I2C_LCD.h"
 
#define IDLE   0
#define DONE   1
#define F_CLK  80000000UL
#define MyI2C_LCD I2C_LCD_1
 
COMP_HandleTypeDef hcomp1;
TIM_HandleTypeDef htim1;
I2C_HandleTypeDef hi2c1;
volatile uint8_t State = IDLE;
volatile uint32_t T1 = 0;
volatile uint32_t T2 = 0;
volatile uint32_t Ticks = 0;
volatile uint16_t TIM1_OVC = 0;
volatile uint32_t Freq = 0;
char FreqString[16] = {'\0'};
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_COMP1_Init(void);
static void MX_TIM1_Init(void);
static void MX_I2C1_Init(void);
 
int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_COMP1_Init();
  MX_TIM1_Init();
  MX_I2C1_Init();
  HAL_COMP_Start(&hcomp1);
  HAL_TIM_Base_Start_IT(&htim1);
  HAL_TIM_IC_Start_IT(&htim1, TIM_CHANNEL_1);
  I2C_LCD_Init(MyI2C_LCD);
 
  while (1)
  {
      if(Freq != 0)
      {
        sprintf(FreqString, "%lu Hz", Freq);
        I2C_LCD_Clear(MyI2C_LCD);
        I2C_LCD_SetCursor(MyI2C_LCD, 0, 0);
        I2C_LCD_WriteString(MyI2C_LCD, "Measured Frequency:");
        I2C_LCD_SetCursor(MyI2C_LCD, 0, 1);
        I2C_LCD_WriteString(MyI2C_LCD, FreqString);
        HAL_Delay(300);
      }
  }
}
 
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef* htim)
{
    if(State == IDLE)
    {
        T1 = TIM1->CCR1;
        TIM1_OVC = 0;
        State = DONE;
    }
    else if(State == DONE)
    {
        T2 = TIM1->CCR1;
        Ticks = (T2 + (TIM1_OVC * 65536)) - T1;
        Freq = (uint32_t)(F_CLK/Ticks);
        State = IDLE;
    }
}
 
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
    TIM1_OVC++;
}
