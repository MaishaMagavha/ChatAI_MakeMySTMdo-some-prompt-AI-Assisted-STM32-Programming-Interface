#include "main.h"
 
SPI_HandleTypeDef hspi1;
UART_HandleTypeDef huart1;
 
uint8_t RX_Data[1652] = {0};
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART1_UART_Init(void);
 
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_SPI1_Init();
    MX_USART1_UART_Init();
 
    // Receive SPI Data (Blocking Mode) Polling
    HAL_SPI_Receive(&hspi1, RX_Data, sizeof(RX_Data), 5000);
    HAL_UART_Transmit(&huart1, RX_Data, sizeof(RX_Data), 5000);
 
    while (1)
    {
 
    }
}
