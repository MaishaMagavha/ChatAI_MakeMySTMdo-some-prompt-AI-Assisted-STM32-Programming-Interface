#include "main.h"
 
TIM_HandleTypeDef htim2;
UART_HandleTypeDef huart1;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
static void MX_USART1_UART_Init(void);
 
int main(void)
{
    uint8_t MSG[50] = {'\0'};
 
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_TIM2_Init();
    MX_USART1_UART_Init();
    HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);
 
    while (1)
    {
        if(HAL_GPIO_ReadPin (GPIOA, GPIO_PIN_2))
        {
            sprintf(MSG, "Encoder Switch Released, Encoder Ticks = %d\n\r", ((TIM2->CNT)>>2));
            HAL_UART_Transmit(&huart1, MSG, sizeof(MSG), 100);
        }
        else
        {
            sprintf(MSG, "Encoder Switch Pressed,  Encoder Ticks = %d\n\r", ((TIM2->CNT)>>2));
            HAL_UART_Transmit(&huart1, MSG, sizeof(MSG), 100);
        }
        HAL_Delay(100);
    }
}
