/*
 * LAB Name: STM32 Button Debouncing (Delay)
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#define Button1_Pin     GPIO_PIN_7  // The GPIO Pin Number of Button1
#define Button1_GPIO    GPIOA       // The GPIO Port of Button1 Pin
#define LED1_Pin     GPIO_PIN_6     // The GPIO Pin Number of LED1
#define LED1_GPIO    GPIOA          // The GPIO Port of LED1 Pin
 
uint8_t BtnState = 0;
 
int main(void){
    ...
    BtnState = HAL_GPIO_ReadPin(Button1_GPIO, Button1_Pin);
    if(BtnState == 1)
    {
        HAL_Delay(20);
        BtnState = HAL_GPIO_ReadPin(Button1_GPIO, Button1_Pin);
        if(BtnState == 1)
        {
            // Toggle The Output LED Pin
            HAL_GPIO_TogglePin(LED1_GPIO, LED1_Pin);
        }
    }
    ...
}

/*  
Using delay for button debouncing is not recommended at all. But if you’re prototyping something really quick and only need one button, this can suffice. However, I’d highly recommend that you keep going with this tutorial and check the other button debouncing techniques presented hereafter.
*/
