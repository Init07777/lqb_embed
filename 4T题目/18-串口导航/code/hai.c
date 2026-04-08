#include "headfile.h"
#ifndef IRRELATIVE
#define IRRELATIVE
uint8_t led_state;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		led_state = 1 - led_state;
	}
}
char text[20];
float distance, vol;
float DISTANCE_GET()
{
	HAL_ADC_Start(&hadc2);
	vol = HAL_ADC_GetValue(&hadc2) * 3.3 / 4096 ;
	if(vol > 3.0)
		distance = 300;
	else
		distance = vol / 3 * 300;
}

uint8_t B1_state = 10, B1_laststate = 10, B2_state = 10, B2_laststate = 10, B3_state = 10, B3_laststate = 10, B4_state = 10, B4_laststate = 10, result;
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
uint8_t N = 1, page = 1;
uint8_t rec_data, left_flag, right_flag, error_flag, wait_flag;
char send_buff[20];
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
	{
		if(page == 1)
		{
			if(rec_data == 'L')
			{
				left_flag = 1;
				TIM3->CNT = 0;
				N = 2;
			}
			else if(rec_data == 'R')
			{
				right_flag = 1;
				TIM3->CNT = 0;
				N = 3;
			}
			else
				error_flag = 1;
		}
		else  //偏离界面返回WAIT
			wait_flag = 1;
		
		HAL_UART_Receive_IT(&huart1, &rec_data, 1);
	}
}

void rec_deal()
{
	if(wait_flag == 1)
	{
		sprintf(send_buff, "WAIT\r\n");
		HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
		wait_flag = 0;
	}
	if(error_flag == 1)
	{
		sprintf(send_buff, "ERROR\r\n");
		HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
		error_flag = 0;
	}
	#ifndef TURN
	#define TURN 
	if(left_flag == 1)
	{
		if(TIM3->CNT < 50000)
		{
			if(B3_KEY() == 1) //完成左转
			{
				sprintf(send_buff, "Success\r\n");
				HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
				left_flag = 0;
				N = 1;
				HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET); //关闭led1
				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
				HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
			}
		}
		else  //未在5秒内左转
		{
			page = 2;
			LCD_Clear(Black);
			sprintf(send_buff, "Warn\r\n");
			HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			left_flag = 0;
		}
	}
	if(right_flag == 1)
	{
		if(TIM3->CNT < 50000)
		{
			if(B4_KEY() == 1) //右转
			{
				sprintf(send_buff, "Success\r\n");
				HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
				right_flag = 0;
				N = 1;
				HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET); //关闭led1
				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET);
				HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
			}
		}
		else  //未在5秒内右转
		{
			page = 2;
			LCD_Clear(Black);
			sprintf(send_buff, "Warn\r\n");
			HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			right_flag = 0;
		}
	}
	#endif
}


void lcd_show()
{
	DISTANCE_GET();
	if(page == 1)
	{
		#ifndef PAGE1_DISPLAY
		#define PAGE1_DISPLAY
		sprintf(text, "        DATA   ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		
		if(N == 1)      //直行
		{
			sprintf(text, "       N:S   ");
			LCD_DisplayStringLine(Line3, (uint8_t *)text);
		}
		else if(N == 2) //左转
		{
			sprintf(text, "       N:L   ");
			LCD_DisplayStringLine(Line3, (uint8_t *)text);
			
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, led_state);
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
		}
		else if(N == 3) //右转
		{
			sprintf(text, "       N:R   ");
			LCD_DisplayStringLine(Line3, (uint8_t *)text);
			
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, led_state);
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
		}
		sprintf(text, "       D:%.1f    ", distance);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		#endif
		#ifndef PAGE1_TURN
		#define PAGE1_TURN
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
		if(left_flag == 0)  //不知为何会干扰deal函数中的按键
		{
			if(B3_KEY() == 1)  //非法转向
			{
				page = 2;
				LCD_Clear(Black);
				sprintf(send_buff, "Warn\r\n");
				HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			}
//			right_flag = 0;  //应该右转时左转的话，此时已进入偏离状态，右转应该解除等待
		}
		if(right_flag == 0)
		{
			if(B4_KEY() == 1)  //非法转向
			{
				page = 2;
				LCD_Clear(Black);
				sprintf(send_buff, "Warn\r\n");
				HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			}
//			left_flag = 0;
		}
		#endif
	}
	if(page == 2)
	{
		sprintf(text, "        WARN   ");
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);  //直接关掉所有灯
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
		if(B1_KEY() == 1) //转向
		{
			sprintf(send_buff, "Success\r\n");
			HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			
			page = 1;
			LCD_Clear(Black);
			N = 1;
		}
	}
}
