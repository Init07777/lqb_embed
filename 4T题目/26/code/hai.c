#include "headfile.h"
#ifndef IRRELATIVE
#define IRRELATIVE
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
uint8_t is_2s_flag = 0;  //未达2s为1,达到为2
uint8_t B4_KEY()
{
	B4_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
	if(B4_state == 0 && B4_laststate == 1) //按下返回1
	{
		result = 1;
		is_2s_flag = 1;
		TIM6->CNT = 0;
	}
	else if(B4_state == 0 && B4_laststate == 0) //按住返回0
	{
		if(is_2s_flag == 1)
			if(TIM6->CNT > 20000) //按住两秒
				is_2s_flag = 2;
		result = 0;
	}
	else //松开返回2或0
	{
		if(is_2s_flag == 2)
			result = 2;
		else
			result = 0;
//		else if(is_2s_flag == 1 && TIM6->CNT <20000) //按下但未满2s
//			result = 1;
		is_2s_flag = 0;
	}
	B4_laststate = B4_state;
	return result;
}
#endif
uint8_t page = 1;
uint8_t M = 0;  //0为低频
uint8_t R_K_flag = 0, is_5s_flag = 0, clock_flag = 0, MAX_flag, is_change_flag;  //0为修改R ,is_change为1MH不变，为2变
uint8_t Duty_cycle;
float V, MH, ML, V_last;
uint8_t R = 1, K = 1, N = 0, temp_R = 1, temp_K = 1;

char text[20];
void lcd_show()
{
	Duty_cycle_GET();
	if(B1_KEY() == 1) //切换界面
	{
		page = page % 3 + 1;
		if(page == 2)
			R_K_flag = 0;
		if(page == 3)  //退出参数界面
		{
			R = temp_R;
			K = temp_K;
		}
	}
	if(page == 1)
	{
		if(B2_KEY() == 1)  //改变频率
		{
			if(is_5s_flag == 0) //5s后才可修改
			{
				is_5s_flag = 1; //为1代表处于5s内
				TIM4->CNT = 0;
			}
		}
		uint8_t a = B4_KEY();
		if(a == 2)  //锁定
			clock_flag = 1;
		else if(a == 1)  //解锁
			clock_flag = 0;
			
		}
		sprintf(text, "        DATA  ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		if(M == 0)
		{
			if(MAX_flag == 0 && V > ML)
			{
				MAX_flag = 1;
				TIM8->CNT = 0;
			}
			else if(MAX_flag == 1)
			{
				if(TIM8->CNT < 20000) 
				{
					if(V != V_last)
						is_change_flag = 1;
				}
				else if(TIM8->CNT >= 20000)
				{
					is_change_flag = 2;
				}
				if(is_change_flag == 2)
				{
					ML = V;
					MAX_flag = 0;
					is_change_flag = 0;
				}
				else if(is_change_flag == 1)
				{
					is_change_flag = 0;
					MAX_flag = 0;
				}
			}
			sprintf(text, "     M=L   ");
		}
		else
		{
			if(MAX_flag == 0 && V > MH)
			{
				MAX_flag = 1;
				TIM8->CNT = 0;
			}
			else if(MAX_flag == 1)
			{
				if(TIM8->CNT < 20000) 
				{
					if(V != V_last)
						is_change_flag = 1;
				}
				else if(TIM8->CNT >= 20000)
				{
					is_change_flag = 2;
				}
				if(is_change_flag == 2)
				{
					MH = V;
					MAX_flag = 0;
					is_change_flag = 0;
				}
				else if(is_change_flag == 1)
				{
					is_change_flag = 0;
					MAX_flag = 0;
				}
			}
			sprintf(text, "     M=H   ");
		}
		V_last = V;
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     P=%d%%    ", Duty_cycle);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text, "     V=%.1f    ", V);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
	else if(page == 2)
	{
		if(B2_KEY() == 1)
			R_K_flag = 1 - R_K_flag;
		if(B3_KEY() == 1) //加
		{
			if(R_K_flag == 0)
				temp_R = temp_R % 10 + 1;
			else
				temp_K = temp_K % 10 + 1;
		}
		if(B4_KEY() == 1) //减
		{
			if(R_K_flag == 0)
			{
				temp_R--;
				if(temp_R == 0)
					temp_R = 10;
			}
			else
			{
				temp_K--;
				if(temp_K == 0)
					temp_K = 10;
			}
		}
		sprintf(text, "        PARA  ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "     R=%d   ", temp_R);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     K=%d   ", temp_K);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text, "              ");
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
	else
	{
		sprintf(text, "        RECD  ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "     N=%d   ", N);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     MH=%.1f     ", MH);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text, "     ML=%.1f     ", ML);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
}	
uint8_t led2_state;
void led_show()
{
	if(page == 1)
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	}
	if(is_5s_flag == 1)
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, led2_state);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	}
	if(clock_flag == 1)
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	}
}	
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM4)
		if(is_5s_flag == 1)
		{
			is_5s_flag = 0; //为0代表5s已过
			M = 1 - M;
			N++;
		}
	if(htim->Instance == TIM7)
	{
		led2_state = 1 - led2_state;
		if(is_5s_flag == 1) //正在5s内
		{
			if(M == 0) //由低变高
				TIM2->PSC -= 2; 
			else
				TIM2->PSC += 2; 
		}
	}
}
void Duty_cycle_GET()
{
	if(clock_flag == 0)
	{
		HAL_ADC_Start(&hadc2);
		float vol = HAL_ADC_GetValue(&hadc2) * 3.3 / 4096;
		if(vol < 1)
			TIM2->CCR2 = 10;
		else if(vol > 3)
			TIM2->CCR2 = 85;
		else
			TIM2->CCR2 = (uint8_t)(75 / 2.0 * (vol - 1) + 10);
		Duty_cycle = TIM2->CCR2;
	}
}
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM3)
	{
		TIM3->CNT = 0;
		uint32_t cap = TIM3->CCR2;
		uint32_t fre = 80000000 / 80 / cap;
		V = fre * 2 * 3.14 / 100 / K;
	}
}


