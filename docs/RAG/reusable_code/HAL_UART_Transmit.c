#include "main.h"
 
UART_HandleTypeDef huart2;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
 
int main(void)
{
  uint8_t MSG[35] = {'\0'};
  uint8_t X = 0;
  
  HAL_Init();
 
  SystemClock_Config();
 
  MX_GPIO_Init();
  MX_USART2_UART_Init();
 
  while (1)
  {
     sprintf(MSG, "Hello Dudes! Tracing X = %d\r\n", X);
     HAL_UART_Transmit(&huart2, MSG, sizeof(MSG), 100);
     HAL_Delay(500);
     X++;
  }
}
