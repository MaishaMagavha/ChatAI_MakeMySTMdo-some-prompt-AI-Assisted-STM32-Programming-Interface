/*
 * LAB Name: STM32 Button Debouncing (Delay + Counter)
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#define Button1_Pin     GPIO_PIN_7  // The GPIO Pin Number of Button1
#define Button1_GPIO    GPIOA       // The GPIO Port of Button1 Pin
#define LED1_Pin     GPIO_PIN_6     // The GPIO Pin Number of LED1
#define LED1_GPIO    GPIOA          // The GPIO Port of LED1 Pin
 
uint8_t BtnState = 0;
uint8_t BtnDebounce_Counter = 0;
 
int main(void){
    ...
    BtnState = HAL_GPIO_ReadPin(Button1_GPIO, Button1_Pin);
    if(BtnState == 1)
    {
        HAL_Delay(1);
        BtnState = HAL_GPIO_ReadPin(Button1_GPIO, Button1_Pin);
        if(BtnState == 1)
        {
            BtnDebounce_Counter++;
            if(BtnDebounce_Counter >= 20)
            {
                // Toggle The Output LED Pin
                HAL_GPIO_TogglePin(LED1_GPIO, LED1_Pin);
                BtnDebounce_Counter = 0;
            }
        }
        else
        {
            BtnDebounce_Counter = 0;
        }
    }
    ...
}
