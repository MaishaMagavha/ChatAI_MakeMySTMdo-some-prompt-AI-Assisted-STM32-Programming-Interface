#include "main.h"
 
TIM_HandleTypeDef htim2;
 
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
 
int main(void)
{
    uint16_t DAC_OUT[4] = {0, 310, 620, 930};
    uint8_t i = 0;
 
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_TIM2_Init();
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
 
    while (1)
    {
        TIM2->CCR1 = DAC_OUT[i++];
        if(i == 4)
            i = 0;
        HAL_Delay(50);
    }
}
