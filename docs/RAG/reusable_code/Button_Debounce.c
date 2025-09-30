/*
 * LAB Name: STM32 Button Debouncing (Without Delay)
 * Author: Khaled Magdy
 * For More Info Visit: www.DeepBlueMbedded.com
*/
#define Button1_Pin     GPIO_PIN_7  // The GPIO Pin Number of Button1
#define Button1_GPIO    GPIOA       // The GPIO Port of Button1 Pin
#define LED1_Pin     GPIO_PIN_6     // The GPIO Pin Number of LED1
#define LED1_GPIO    GPIOA          // The GPIO Port of LED1 Pin
 
uint32_t SysTicks = 0;
uint32_t LastDebounceTime = 0;  // The Last Time The Output Pin Was Toggled
uint32_t DebounceDelay = 20;    // The Ddebounce Time; increase it if the output still flickers
uint8_t BtnState;               // The Current Reading From The Input Pin
uint8_t LastBtnState = 0;       // The previous reading from The Input Pin
 
int main(void){
    uint8_t TempBtnReading;
    ...
    ...
    TempBtnReading = HAL_GPIO_ReadPin(Button1_GPIO, Button1_Pin); // read the state of the switch into a local variable:
    if(TempBtnReading != LastBtnState) // If the switch changed, due to noise or pressing:
    {
        LastDebounceTime = SysTicks; // reset the debouncing timer
    }
    if((SysTicks - LastDebounceTime) > DebounceDelay)
    {
        if(TempBtnReading != BtnState)
        {
            BtnState = TempBtnReading;
            if(BtnState == 1)
            {
                HAL_GPIO_TogglePin(LED1_GPIO, LED1_Pin); // Toggle The Output LED Pin
            }
        }
    }
    LastBtnState = TempBtnReading;
    ...
    ...
}
 
void SysTick_CallBack(void)
{
    SysTicks++;
    ...
}
