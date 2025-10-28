// main.c - auto-generated code sections



// === AI Generated Code ===
/**
 * @file blink_led_pb6.c
 * @brief Blinks LED on pin PB6 using STM32F051C6TX HAL library
 * 
 * This application configures PB6 as GPIO output and blinks the LED
 * with a 1 second on/off cycle using HAL_Delay for timing.
 */

#include "main.h"
#include "stm32f0xx_hal.h"

/* Private defines */
#define LED6_PIN GPIO_PIN_6
#define LED6_GPIO_PORT GPIOB
#define BLINK_DELAY_MS 1000

/* Private variables */
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

/* USER CODE BEGIN PFP */
void LED6_Blink(void);
void LED6_On(void);
void LED6_Off(void);
void LED6_Toggle(void);
/* USER CODE END PFP */

/**
 * @brief The application entry point.
 * @retval int
 */
int main(void)
{
    /* USER CODE BEGIN 1 */

    /* USER CODE END 1 */

    /* MCU Configuration */
    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* Configure the system clock */
    SystemClock_Config();

    /* Initialize all configured peripherals */
    MX_GPIO_Init();

    /* USER CODE BEGIN 2 */
    
    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        /* USER CODE BEGIN 3 */
        LED6_Blink();
        /* USER CODE END 3 */
    }
    /* USER CODE END WHILE */
}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* USER CODE BEGIN MX_GPIO_Init_1 */

    /* USER CODE END MX_GPIO_Init_1 */

    /* GPIO Ports Clock Enable */
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /* Configure GPIO pin Output Level */
    HAL_GPIO_WritePin(LED6_GPIO_PORT, LED6_PIN, GPIO_PIN_RESET);

    /* Configure GPIO pin : PB6 */
    GPIO_InitStruct.Pin = LED6_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED6_GPIO_PORT, &GPIO_InitStruct);

    /* USER CODE BEGIN MX_GPIO_Init_2 */

    /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/**
 * @brief Blinks LED6 on PB6 with 1 second on/off cycle
 * @param None
 * @retval None
 */
void LED6_Blink(void)
{
    LED6_On();
    HAL_Delay(BLINK_DELAY_MS);
    LED6_Off();
    HAL_Delay(BLINK_DELAY_MS);
}

/**
 * @brief Turns LED6 ON (PB6 HIGH)
 * @param None
 * @retval None
 */
void LED6_On(void)
{
    HAL_GPIO_WritePin(LED6_GPIO_PORT, LED6_PIN, GPIO_PIN_SET);
}

/**
 * @brief Turns LED6 OFF (PB6 LOW)
 * @param None
 * @retval None
 */
void LED6_Off(void)
{
    HAL_GPIO_WritePin(LED6_GPIO_PORT, LED6_PIN, GPIO_PIN_RESET);
}

/**
 * @brief Toggles LED6 state on PB6
 * @param None
 * @retval None
 */
void LED6_Toggle(void)
{
    HAL_GPIO_TogglePin(LED6_GPIO_PORT, LED6_PIN);
}

/* USER CODE END 4 */

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Initializes the RCC Oscillators according to the specified parameters
    * in the RCC_OscInitTypeDef structure.
    */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
    */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                |RCC_CLOCKTYPE_PCLK1;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
 * @brief This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
    /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
/**
 * @brief Reports the name of the source file and the source line number
 *        where the assert_param error has occurred.
 * @param file: pointer to the source file name
 * @param line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
// === End AI Generated Code ===
