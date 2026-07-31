/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#define OFFSET 50

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim4;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
volatile uint8_t Sine_Table[360] =
	{ 50, 51, 52, 53, 53, 54, 55, 56, 57, 58, 59, 60, 60, 61,
	  62, 63, 64, 65, 65, 66, 67, 68, 69, 70, 70, 71, 72, 73,
	  73, 74, 75, 76, 76, 77, 78, 79, 79, 80, 81, 81, 82, 83,
	  83, 84, 85, 85, 86, 87, 87, 88, 88, 89, 89, 90, 90, 91,
	  91, 92, 92, 93, 93, 94, 94, 95, 95, 95, 96, 96, 96, 97,
	  97, 97, 98, 98, 98, 98, 99, 99, 99, 99, 99, 99, 100, 100,
	  100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100,
	  100, 100, 100, 99, 99, 99, 99, 99, 99, 98, 98, 98, 98, 97,
	  97, 97, 96, 96, 96, 95, 95, 95, 94, 94, 93, 93, 92, 92, 91,
	  91, 90, 90, 89, 89, 88, 88, 87, 87, 86, 85, 85, 84, 83, 83,
	  82, 81, 81, 80, 79, 79, 78, 77, 76, 76, 75, 74, 73, 73, 72,
	  71, 70, 70, 69, 68, 67, 66, 65, 65, 64, 63, 62, 61, 60, 60,
	  59, 58, 57, 56, 55, 54, 53, 53, 52, 51, 50, 49, 48, 47, 47,
	  46, 45, 44, 43, 42, 41, 40, 40, 39, 38, 37, 36, 35, 35, 34,
	  33, 32, 31, 30, 30, 29, 28, 27, 27, 26, 25, 24, 24, 23, 22,
	  21, 21, 20, 19, 19, 18, 17, 17, 16, 15, 15, 14, 13, 13, 12,
	  12, 11, 11, 10, 10, 9, 9, 8, 8, 7, 7, 6, 6, 5, 5, 5, 4, 4, 4,
	  3, 3, 3, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,
	  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2,
	  3, 3, 3, 4, 4, 4, 5, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11,
	  11, 12, 12, 13, 13, 14, 15, 15, 16, 17, 17, 18, 19, 19, 20, 21,
	  21, 22, 23, 24, 24, 25, 26, 27, 27, 28, 29, 30, 30, 31, 32, 33,
	  34, 35, 35, 36, 37, 38, 39, 40, 40, 41, 42, 43, 44, 45, 46, 47,
	  47, 48, 49 };

uint8_t ResetString[] = "**************\r\n* Set Values *\r\n**************\r\n\n";
uint8_t FrequencyString[] = "*Choose Frequency*: \r\n";
uint8_t AmplitudeString[] = "*Choose Amplitude*: \r\n";
uint8_t FrequencyBuffer[3];
uint8_t AmplitudeBuffer[3];
uint8_t FrequencyIndex = 0;
uint8_t AmplitudeIndex = 0;
uint16_t SineAmplitude = 100;
uint16_t ButtonON = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM4_Init(void);
static void MX_TIM2_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM4_Init();
  MX_TIM2_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  //Start the PWM in Timer 3
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);

  //Transmit the restart message in the UART
  HAL_UART_Transmit(&huart2, ResetString, sizeof(ResetString), 100);

  //Transmit the Frequency requirement string
  HAL_UART_Transmit(&huart2, FrequencyString, sizeof(FrequencyString), 100);

  //Receive the Frequency value
  HAL_UART_Receive_IT(&huart2, FrequencyBuffer, 1);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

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
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 15;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 99;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 50;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 15;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 46;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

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
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin : PD0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure peripheral I/O remapping */
  __HAL_AFIO_REMAP_PD01_ENABLE();

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
	static uint16_t i = 0;

	//If the index is higher than the sine table size,
	//it returns to the initial position in the table
	if(i > 360)
		i = 0;

	//If the index is lower than the sine table size,
	//it keeps walking through it
	else
		i++;

	//Put the sine table's values in the pulse pointer, as the Duty Cycle
	TIM2->CCR2 = Sine_Table[i];
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	static uint16_t i = 0;

	//Temporary Sine variable
	static signed int TempSine = 0;

	//If the index is higher than the sine table size,
	//it returns to the initial position in the table
	if(i > 360)
		i = 0;

	//If the index is lower than the sine table size,
	//it keeps walking through it
	else
		i++;

	//Put aside the offset so the sine table can be multiplied
	TempSine = Sine_Table[i] - OFFSET;

	//Multiply the sine values to the desirable amplitude percentage
	TempSine *= SineAmplitude;

	//As the values will be received in percentage,
	//it is necessary to divide it by 100
	TempSine /= 100;

	//Add the offset again
	TempSine += OFFSET;

	//Put the new values in the pulse pointer, as the Duty Cycle
	TIM2->CCR2 = TempSine;
}

void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin)
{
	//There will be a string for visual organization purpose
	//HAL_UART_Transmit(&huart2, (uint8_t *)"----\r\n\n", size of("----\r\n\n"), 100);
//Transmit the Amplitude String every time the button is pressed
	HAL_UART_Transmit(&huart2, AmplitudeString, sizeof(AmplitudeString), 100);

	//Abort the reception not to overwrite the buffer
	HAL_UART_AbortReceive_IT(&huart2);

	//Receive the new amplitude value
	HAL_UART_Receive_IT(&huart2, &AmplitudeBuffer[0], 1);

	//This callback is associated with the flag created
	ButtonON = 1;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) //UART
{
uint16_t SineFrequency;

   //If the User's Button is not activated, then this loop happens
   if (ButtonON != 1){
	HAL_UART_Transmit(&huart2, &FrequencyBuffer[FrequencyIndex], 1,100);

	//if the frequency index is the same size as the buffer's value, then:
	if(FrequencyIndex >= (sizeof(FrequencyBuffer)-1)){
		//The index returns to the initial position
		FrequencyIndex = 0;

		//There will be a string for visual organization purpose
		//HAL_UART_Transmit(&huart2, (uint8_t *)"\r\n\n", size of("\r\n\n"), 100);

		//The frequency variable updates its value to the value received
		SineFrequency = ((FrequencyBuffer[0]-0x30)*100) + ((FrequencyBuffer[1]-0x30)*10) + (FrequencyBuffer[2]-0x30);

		//The auxiliary timer frequency is modified accordingly
		uint16_t AuxTimerFreq = SineFrequency * 360;

		//The counter period is modified based on the new auxiliary timer frequency
		uint16_t CounterPeriod = (1000000)/(AuxTimerFreq - 1);

		//The new value will officially updated
		htim4.Init.Period = CounterPeriod;

		//There will be an initialization function
		HAL_TIM_Base_Init(&htim4);

		//The timer is started with the new values
		HAL_TIM_Base_Start_IT(&htim4);

		//The frequency string is activated again to keeps it in loop
		HAL_UART_Transmit(&huart2, FrequencyString, sizeof(FrequencyString), 100);

		//Receive the Frequency value
		HAL_UART_Receive_IT(&huart2, FrequencyBuffer, 1);

	//If the frequency index is lower than the buffer's value, then:
	} else{
	     //The index keeps walking through the buffer size until it is completed
	     FrequencyIndex++;

	     //The receive frequency function is activated until the buffer is completed
	     HAL_UART_Receive_IT(&huart2, &FrequencyBuffer[FrequencyIndex], 1);
	}
   }
   //If the User's Button is activated, then this loop happens
   else{
	HAL_UART_Transmit(&huart2, &AmplitudeBuffer[AmplitudeIndex], 1, 100);

	//if the amplitude index is the same size as the buffer's value, then:
	if(AmplitudeIndex >= (sizeof(AmplitudeBuffer)-1)){
		//The index returns to the initial position
		AmplitudeIndex = 0;

		//There will be a string for visual organization purpose
		HAL_UART_Transmit(&huart2, (uint8_t *)"\r\n\n", sizeof("\r\n\n"), 100);

		//The amplitude variable updates its value to the value received
		SineAmplitude = ((AmplitudeBuffer[0]-0x30)*100) + ((AmplitudeBuffer[1]-0x30)*10) + (AmplitudeBuffer[2]-0x30);

		//This loop takes any value higher than 100 and set it to 100, which is the maximum value possible
		if(SineAmplitude > 100)
			SineAmplitude = 100;

		//This will return the flag to 0, so it can switch back to the frequency loop
		ButtonON = 0;

		//The frequency string is activated again to keeps it in loop
		HAL_UART_Transmit(&huart2, FrequencyString, sizeof(FrequencyString), 100);

		//The value of the frequency can be updated again
		HAL_UART_Receive_IT(&huart2, FrequencyBuffer, 1);
		}
	//If the amplitude index is lower than the buffer's value, then:
	else
	{
		//The index keeps walking through the buffer size until it is completed
		AmplitudeIndex++;

		//The receive amplitude function is activated until the buffer is completed
		HAL_UART_Receive_IT(&huart2, &AmplitudeBuffer[AmplitudeIndex], 1);
	}
   }
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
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

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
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
