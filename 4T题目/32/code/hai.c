#include "headfile.h"
#ifndef ir
#define ir
uint8_t B1_s = 10, B1_ls = 10, B2_s = 10, B2_ls = 10, B3_s = 10, B3_ls = 10, B4_s = 10, B4_ls = 10, result;
uint8_t B1_KEY()
{
	B1_s = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(B1_s == 0 && B1_ls == 1)
		result = 1;
	else
		result = 0;
	B1_ls = B1_s;
	return result;
}
uint8_t B2_KEY()
{
	B2_s = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);
	if(B2_s == 0 && B2_ls == 1)
		result = 1;
	else
		result = 0;
	B2_ls = B2_s;
	return result;
}
uint8_t B3_KEY()
{
	B3_s = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
	if(B3_s == 0 && B3_ls == 1)
		result = 1;
	else
		result = 0;
	B3_ls = B3_s;
	return result;
}
uint8_t B4_KEY()
{
	B4_s = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
	if(B4_s == 0 && B4_ls == 1)
		result = 1;
	else
		result = 0;
	B4_ls = B4_s;
	return result;
}
#endif
char text[20], send_buff[20];
uint32_t F1, F2, BF = 2500, temp_BF;
uint8_t page = 1, rec_data, count, rec_flag, rec_buff[20], OK_flag = 0;
void rec_deal()
{
	if(rec_flag == 1)
	{
		if(TIM7->CNT > 15)
		{
			if(rec_buff[0] == 'F' && rec_buff[1] == '1')
			{
				if(F1 > BF)
				{
					OK_flag = 1;
					sprintf(send_buff, "F1,OK");
					HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
				}
				else
				{
					OK_flag = 2;
					sprintf(send_buff, "F1,ERROR");
					HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
				}
			}
			else if(rec_buff[0] == 'F' && rec_buff[1] == '2')
			{
				if(F2 > BF)
				{
					OK_flag = 3;
					sprintf(send_buff, "F2,OK");
					HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
				}
				else
				{
					OK_flag = 4;
					sprintf(send_buff, "F2,ERROR");
					HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
				}
			}
			for(int i = 0; i < count; i++) rec_buff[i] = 0;
			count = 0;
			rec_flag = 0;
		}
	}
}
void lcd_show()
{
	rec_deal();
	if(B1_KEY() == 1)
	{
		if(page == 1)
		{
			page = 2;
			temp_BF = BF;
		}
		else page = 1;
	}
	if(page == 1)
	{
		sprintf(text, "        DATA   ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "      F1:%dHZ     ", F1);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "      F2:%dHZ     ", F2);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		
		if(OK_flag == 0)
			sprintf(text, "      RX:N/A   ");
		else if(OK_flag == 1)
			sprintf(text, "      RX:F1,OK     ");
		else if(OK_flag == 2)
			sprintf(text, "      RX:F1,ERROR     ");
		else if(OK_flag == 3)
			sprintf(text, "      RX:F2,OK     ");
		else if(OK_flag == 4)
			sprintf(text, "      RX:F2,ERROR     ");
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
		
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
		if(OK_flag == 1 || OK_flag == 3)
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 0);
		else
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, 1);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
		
		
	}
	else if(page == 2)
	{
		if(B2_KEY() == 1)
		{
			if(temp_BF == 5000)
				temp_BF = 1000;
			else
				temp_BF += 500;
		}
		uint8_t b = B3_KEY();
		if(b == 1)
		{
			if(temp_BF == 1000)
				temp_BF = 5000;
			else
				temp_BF -= 500;
		}
	  if(B4_KEY() == 1)
			BF = temp_BF;
		sprintf(text, "        PARA   ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "     BF:%dHZ     ", temp_BF);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "                   ");
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text, "                   ");
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
	{
		rec_flag = 1;
		TIM7->CNT = 0;
		rec_buff[count] = rec_data;
		count++;
		HAL_UART_Receive_IT(&huart1, &rec_data, 1);
	}
}
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		TIM2->CNT = 0;
		uint32_t cap1 = TIM2->CCR1;
		F2 = 80000000 / 80 / cap1;
	}
	if(htim->Instance == TIM3)
	{
		TIM3->CNT = 0;
		uint32_t cap2 = TIM3->CCR1;
		F1 = 80000000 / 80 / cap2;
	}
}
