/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "adc.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "headfile.h"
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

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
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
  MX_ADC2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM6_Init();
  MX_TIM7_Init();
  /* USER CODE BEGIN 2 */
	HAL_TIM_Base_Start(&htim4);
	HAL_TIM_Base_Start(&htim6);  //是否到达三秒
	HAL_TIM_Base_Start(&htim7);  //工作状态三秒
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
	LCD_Init();
	LCD_Clear(Black);
	LCD_SetTextColor(White);
	LCD_SetBackColor(Black);
	char text[20];
	uint8_t page = 1, time = 10, flag165 = 0, time_stop_flag = 0;
	float vol;
	TIM3->CCR2 = 50;
	uint8_t first_flag = 0;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		vol = get_vol();
		if(page == 1){
			if(vol < 1.65) //切换到工作页面
			{
				if(first_flag == 0) first_flag = 1;
				else if(first_flag == 1)
				{
					page = 3;
					TIM4->CNT = 0;
					HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
				}
			}
			sprintf(text, "       Hello      ");
			LCD_DisplayStringLine(Line1, (uint8_t*)text);
			sprintf(text, "                 ");
			LCD_DisplayStringLine(Line4, (uint8_t*)text);
			
			if(B1_KEY()) //切换到设置页面
			{
				page = 2;
				TIM6->CNT = 0;
			}
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 0);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 1);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, 1);
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
			
		}
		else if(page == 2)  //设置页面
		{
			
			if(B1_KEY()) 
			{
				time = time % 30 + 5;
				TIM6->CNT = 0;
			}
			if(TIM6->CNT > 30000) page = 1;
			
			sprintf(text, "        Set      ");
			LCD_DisplayStringLine(Line1, (uint8_t*)text);
			sprintf(text, "        %d    ", time);
			LCD_DisplayStringLine(Line4, (uint8_t*)text);
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 1);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 1);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, 0);
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
		}
		else if(page == 3)
		{
			if(vol > 1.65 && flag165 == 0) //停止倒计时与输出波
			{
				flag165 = 1;
				TIM7->CNT = 0;
				HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
			}
			if(flag165 == 1) //大于1.65V
			{
				if(TIM7->CNT > 30000)
				{
					page = 1;
					flag165 = 0;
					time = 10;
				}
				else //未满3秒
				{
					if(vol < 1.65 && flag165 == 1) //重新小于1.65V
					{
						flag165 = 0;
						TIM4->CNT = 0;  //继续计时
						HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
					}
				}
			}
			if(!time && time_stop_flag == 0)
			{
				time_stop_flag = 1;
				TIM4->CNT = 0;
				HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
			}
			if(time_stop_flag) //倒计时已结束
			{
				if(TIM4->CNT > 40000) 
				{
					page = 1;
					time_stop_flag = 0;
					time = 10;
				}
			}

			if(TIM4->CNT > 10000 && flag165 == 0 && !time_stop_flag) //小于1.65V倒计时
			{
				TIM4->CNT = 0;
				time--;
			}
			sprintf(text, "     CountDown   ");
			LCD_DisplayStringLine(Line1, (uint8_t*)text);
			sprintf(text, "        %d    ", time);
			LCD_DisplayStringLine(Line4, (uint8_t*)text);
			
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 1);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 0);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, 1);
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
		}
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

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV3;
  RCC_OscInitStruct.PLL.PLLN = 20;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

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
