int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
 
  while (1)
  {
      // IF Button Is Pressed
      if(HAL_GPIO_ReadPin (GPIOA, GPIO_PIN_9))
      {
          // Set The LED ON!
          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
      }
      else
      {
          // Else .. Turn LED OFF!
          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
      }
  }
}
