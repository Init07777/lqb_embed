#include "headfile.h"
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
uint8_t page = 1, B1 = '@', B2 = '@', B3 = '@', D = 50;
int  F = 1000;
uint8_t is_5s_flag = 0, is_5s_flag2 = 0, led1_state = 1, led2_state = 1;
uint8_t password[3] = {1, 2, 3}, error_num = 0, count = 0;
char text[20];
char rec_buff[20];
uint8_t rec_data, rec_flag;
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
void rec_deal()
{
	if(rec_flag == 1)
	{
		if(TIM7->CNT > 15)
		{
			if((rec_buff[0] - '0') == password[0] && (rec_buff[1] - '0') == password[1] && (rec_buff[2] - '0') == password[2] && rec_buff[3] == '-')
			{
				password[0] = rec_buff[4]- '0';
				password[1] = rec_buff[5]- '0';
				password[2] = rec_buff[6]- '0';
			}
			for(uint8_t i = 0; i <count; i++)
				rec_buff[i] = 0;
			count = 0;
			rec_flag = 0;
		}
	}
}
void lcd_show()
{
	rec_deal();
	if(page == 1)
	{
		if(B1_KEY() == 1)
		{
			if(B1 == '@' || B1 == 9) 
				B1 = 0;
			else 
				B1++;
		}
		if(B2_KEY() == 1)
		{
			if(B2 == '@' || B2 == 9) 
				B2 = 0;
			else 
				B2++;
		}
		if(B3_KEY() == 1)
		{
			if(B3 == '@' || B3 == 9) 
				B3 = 0;
			else 
				B3++;
		}
		if(B4_KEY() == 1) //确认密码
		{
			if(B1 == password[0] && B2 == password[1] && B3 == password[2])  //密码匹配
			{
				page = 2;
				is_5s_flag = 1;
				TIM3->CNT = 0;
				TIM2->PSC = 400 - 1;
				TIM2->CCR2 = 10;
				led1_state = GPIO_PIN_RESET;
				F = 2000;
				D = 10;
			}
			else                   //不匹配
			{ 
				B1 = '@';
				B2 = '@';
				B3 = '@';
				error_num++;
				if(error_num >= 3)
				{
					is_5s_flag2 = 1;
					TIM6->CNT = 0;
				}
			}
		}
		sprintf(text, "       PSD     ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		if(B1 == '@') sprintf(text, "    B1:@    ");
		else sprintf(text, "    B1:%d    ", B1);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		if(B2 == '@') sprintf(text, "    B2:@    ");
		else sprintf(text, "    B2:%d    ", B2);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		if(B3 == '@') sprintf(text, "    B3:@    ");
		else sprintf(text, "    B3:%d    ", B3);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
	else if(page == 2)
	{
		sprintf(text, "       STA     ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "    F:%dHz     ", F);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "    D:%d%%     ", D);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text, "                  ");
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, led1_state);
	if(is_5s_flag2 == 1)
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, led2_state);
	else
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM3) //到达5秒
	{
		if(is_5s_flag == 1)
		{
			is_5s_flag = 0;
			TIM2->PSC = 800 - 1;  //恢复为1000Hz
			TIM2->CCR2 = 50;
			
			page = 1;  //切换回界面一
			B1 = '@';
			B2 = '@';
			B3 = '@';
			
			F = 1000;
			D = 50;
			
			led1_state = GPIO_PIN_SET;
		}
	}
	if(htim->Instance == TIM6)
	{
		if(is_5s_flag2 == 1)
			is_5s_flag2 = 0;
	}
	if(htim->Instance == TIM4)
		led2_state = 1 - led2_state;
}