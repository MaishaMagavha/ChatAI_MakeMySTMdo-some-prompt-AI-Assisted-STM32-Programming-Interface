#include "main.h"
 
#define BUFFER_SIZE 100
 
SPI_HandleTypeDef hspi1;
DMA_HandleTypeDef hdma_spi1_rx;
UART_HandleTypeDef huart1;
 
uint8_t RX_Buffer[BUFFER_SIZE] = {0};
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART1_UART_Init(void);
 
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_DMA_Init();
    MX_SPI1_Init();
    MX_USART1_UART_Init();
 
    HAL_SPI_Receive_DMA(&hspi1, RX_Buffer, BUFFER_SIZE);
 
    while (1)
    {
 
    }
}
 
void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef * hspi)
{
    HAL_SPI_Receive_DMA(&hspi1, RX_Buffer, BUFFER_SIZE);
    HAL_UART_Transmit_IT(&huart1, RX_Buffer, BUFFER_SIZE);
}
