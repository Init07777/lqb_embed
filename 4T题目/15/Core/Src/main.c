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
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lcd.h"
#include "string.h"
#include "stdio.h"

#ifndef KEY
#define KEY
uint8_t B1_state = 10, B1_laststate = 10, B2_state = 10, B2_laststate = 10, B3_state = 10, B3_laststate = 10, B4_state = 10, B4_laststate = 10, result = 10;
uint8_t B1_KEY()
{
	B1_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(B1_state == 0 && B1_laststate == 1)
		result = 1;
	else
		result = 0;
	B1_laststate = B1_state;
	return result;
}
uint8_t B2_KEY()
{
	B2_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);
	if(B2_state == 0 && B2_laststate == 1)
		result = 1;
	else
		result = 0;
	B2_laststate = B2_state;
	return result;
}
uint8_t B3_KEY()
{
	B3_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
	if(B3_state == 0 && B3_laststate == 1)
		result = 1;
	else
		result = 0;
	B3_laststate = B3_state;
	return result;
}
uint8_t B4_KEY()
{
	B4_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
	if(B4_state == 0 && B4_laststate == 1)
		result = 1;
	else
		result = 0;
	B4_laststate = B4_state;
	return result;
}
#endif
#ifndef ADC
#define ADC
float RV37, RV38;
float R37_get()
{
	HAL_ADC_Start(&hadc2);
	return HAL_ADC_GetValue(&hadc2) * 3.3 / 4096;
}
float R38_get()
{
	HAL_ADC_Start(&hadc1);
	return HAL_ADC_GetValue(&hadc1) * 3.3 / 4096;
}
#endif


#ifndef LCD_SHOW
#define LCD_SHOW
uint8_t lcd_showmode = 1;

char text[20];
float R37_LOW = 1.2, R37_HIGH = 2.2, R38_LOW = 1.4, R38_HIGH = 3.0;
float R37_is_pass, R38_is_pass, R37_qualified_rate, R38_qualified_rate, R37_old_qualified_rate, R38_old_qualified_rate;
uint8_t R37_total, R38_total, R37_num_qua, R38_num_qua;
uint8_t select = 1;
uint8_t led1flag, led2flag;
void lcd_show()
{
	if(lcd_showmode == 1)
	{
		sprintf(text, "       GOODS");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "     R37:%.2fV", RV37);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     R38:%.2fV", RV38);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		#ifndef QUA
		#define QUA
		if(B2_KEY() == 1)
		{
			R37_total++;
			if(R37_LOW <= RV37 && RV37 <= R37_HIGH)
			{
				R37_is_pass = 1;
				led1flag = 1;
				TIM3->CNT = 0;
				HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_RESET); //led1�?
				HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
				
				R37_num_qua++;
			}
			else
				R37_is_pass = 0;
		}
		if(B3_KEY() == 1)
		{
			R38_total++;
			if(R38_LOW <= RV38 && RV38 <= R38_HIGH)
			{
				R38_is_pass = 1;
				led2flag = 1;
				TIM4->CNT = 0;
				HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_RESET); //led2�?
				HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
				
				R38_num_qua++;
			}
			else
				R38_is_pass = 0;
		}
		#endif
	}
	else if(lcd_showmode == 2)
	{
		sprintf(text, "     STANDARD");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "    SR37:%.1f-%.1f", R37_LOW, R37_HIGH);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "    SR38:%.1f-%.1f", R38_LOW, R38_HIGH);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		#ifndef CHANGE
		#define CHANGE
		if(B2_KEY() == 1) //选择待改变的标准
			select = select % 4 + 1;
		if(B3_KEY() == 1) //改变标准
		{
			if(select == 1 || select == 2)
			{
				R37_num_qua = 0;
				R37_total = 0;
			}
			else
			{
				R38_num_qua = 0;
				R38_total = 0;
			}
			if(select == 1)
			{
				R37_HIGH += 0.2;
				if(R37_HIGH > 3.1)
					R37_HIGH = 2.2;
				
			}
			else if(select == 2)
			{
				R37_LOW += 0.2;
				if(R37_LOW > 2.1)
					R37_LOW = 1.2;
			}
			else if(select == 3)
			{
				R38_HIGH += 0.2;
				if(R38_HIGH > 3.1)
					R38_HIGH = 2.2;
			}
			else if(select == 4)
			{
				R38_LOW += 0.2;
				if(R38_LOW > 2.1)
					R38_LOW = 1.2;
			}
		}
		if(B4_KEY() == 1) //改变标准
		{
			if(select == 1)
			{
				R37_HIGH -= 0.2;
				if(R37_HIGH < 2.1)
					R37_HIGH = 3.0;
				
			}
			else if(select == 2)
			{
				R37_LOW -= 0.2;
				if(R37_LOW < 1.1)
					R37_LOW = 2.0;
			}
			else if(select == 3)
			{
				R38_HIGH -= 0.2;
				if(R38_HIGH < 2.1)
					R38_HIGH = 3.0;
			}
			else if(select == 4)
			{
				R38_LOW -= 0.2;
				if(R38_LOW < 1.1)
					R38_LOW = 2.0;
			}
		}
		#endif
	}
	else if(lcd_showmode == 3)
	{
		if(B4_KEY() == 1)
		{
			R37_num_qua = 0;
			R38_num_qua = 0;
			R37_total = 0;
			R38_total = 0;
		}
		
		if(R37_total == 0)
		{
			R37_qualified_rate = 0;
		}
		else
			R37_qualified_rate = 100.0 * R37_num_qua / R37_total;
		
		if(R38_total == 0)
		{
			R38_qualified_rate = 0;
		}
		else
			R38_qualified_rate = 100.0 * R38_num_qua / R38_total;
		
		if(R37_old_qualified_rate != R37_qualified_rate || R38_old_qualified_rate != R38_qualified_rate)
			LCD_Clear(Black);
		
		sprintf(text, "        PASS");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		
		sprintf(text, "     PR37:%.1f%%", R37_qualified_rate);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     PR38:%.1f%%", R38_qualified_rate);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		
		R37_old_qualified_rate = R37_qualified_rate;
		R38_old_qualified_rate = R38_qualified_rate;
	}
}
#endif
#ifndef UART
#define UART
uint8_t rec_data, rec_buff[20], count, rec_flag;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
	{
		TIM2->CNT = 0;
		rec_buff[count] = rec_data;
		count++;
		rec_flag = 1;
		HAL_UART_Receive_IT(&huart1, &rec_data, 1);
	}
}
char send_buff[20];
void rec_deal()
{
	if(TIM2->CNT > 15)
	{
		if(rec_flag == 1)
		{
			if(rec_buff[0] == 'R' && rec_buff[1] == '3' && rec_buff[2] == '7')
			{
				sprintf(send_buff, "R37:%d,%d,%.1f%%", R37_total, R37_num_qua, R37_qualified_rate);
				HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			}
			if(rec_buff[0] == 'R' && rec_buff[1] == '3' && rec_buff[2] == '8')
			{
				sprintf(send_buff, "R38:%d,%d,%.1f%%", R38_total, R38_num_qua, R38_qualified_rate);
				HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			}
			rec_flag = 0;
			uint8_t i;
			for(i = 0; i < count; i++)
				rec_buff[i] = 0;
			count = 0;
		}
	}
}
#endif

#ifndef LED
#define LED
void led_deal()
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
	if(led1flag == 1)
	{
		if(TIM3->CNT >= 10000)
		{
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
			led1flag = 0;
		}
	}
	if(led2flag == 1)
	{
		if(TIM4->CNT >= 10000)
		{
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET);
			led2flag = 0;
		}
	}
	if(lcd_showmode == 1) HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, GPIO_PIN_RESET);
	else HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, GPIO_PIN_SET);
	if(lcd_showmode == 2) HAL_GPIO_WritePin(GPIOC, GPIO_PIN_11, GPIO_PIN_RESET);
	else HAL_GPIO_WritePin(GPIOC, GPIO_PIN_11, GPIO_PIN_SET);
	if(lcd_showmode == 3) HAL_GPIO_WritePin(GPIOC, GPIO_PIN_12, GPIO_PIN_RESET);
	else HAL_GPIO_WritePin(GPIOC, GPIO_PIN_12, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
}
#endif
#ifndef INIT
#define INIT
void Init()
{
	RV37 = R37_get();
	RV38 = R38_get();
	if(B1_KEY() == 1)
	{
		lcd_showmode = lcd_showmode % 3 + 1;
		LCD_Clear(Black);
	}
	lcd_show();
	rec_deal();
	led_deal();
}
#endif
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
  MX_ADC1_Init();
  MX_ADC2_Init();
  MX_USART1_UART_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	LCD_Init();
	LCD_Clear(Black);
	LCD_SetBackColor(Black);
	LCD_SetTextColor(White);
	
	HAL_TIM_Base_Start(&htim2);
	HAL_TIM_Base_Start(&htim3);
	HAL_TIM_Base_Start(&htim4);
	
	HAL_UART_Receive_IT(&huart1, &rec_data, 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		Init();
		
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
