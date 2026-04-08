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
#ifndef LCD
#define LCD
uint32_t fre;
uint8_t page = 1, PWM_flag = 0, IDLE, VNBR_num, CNBR_num;
float VNBR = 2, CNBR = 3.5;
char text[20];
void PWM()
{
	if(B4_KEY() == 1)
		PWM_flag = 1 - PWM_flag;
	if(PWM_flag == 1)
	{
		HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	}
	else
	{
		HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	}
}
char Ccar[32], Vcar[32], Ctime[32], Vtime[32], rec_buff[23];
uint8_t rec_data, count = 0, rec_flag;
char send_buff[20];
float money; 
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
	{
		rec_flag = 1;
		rec_buff[count] = rec_data;
		count++;
		TIM4->CNT = 0;
		HAL_UART_Receive_IT(&huart1, &rec_data, 1);
	}
}
uint8_t Cpipei()
{
	if((Ccar[0] == rec_buff[5] && Ccar[1] == rec_buff[6] && Ccar[2] == rec_buff[7] && Ccar[3] == rec_buff[8])) 
		return 1;
	else if((Ccar[4] == rec_buff[5] && Ccar[5] == rec_buff[6] && Ccar[6] == rec_buff[7] && Ccar[7] == rec_buff[8])) 
		return 2;
	else if((Ccar[8] == rec_buff[5] && Ccar[9] == rec_buff[6] && Ccar[10] == rec_buff[7] && Ccar[11] == rec_buff[8]))
		return 3;
	else if((Ccar[12] == rec_buff[5] && Ccar[13] == rec_buff[6] && Ccar[14] == rec_buff[7] && Ccar[15] == rec_buff[8]))
		return 4;	 
	else if((Ccar[16] == rec_buff[5] && Ccar[17] == rec_buff[6] &&Ccar[18] == rec_buff[7] && Ccar[19] == rec_buff[8])) 
		return 5;
	else if((Ccar[20] == rec_buff[5] && Ccar[21] == rec_buff[6] && Ccar[22] == rec_buff[7] && Ccar[23] == rec_buff[8])) 
		return 6;
	else if((Ccar[24] == rec_buff[5] && Ccar[25] == rec_buff[6] && Ccar[26] == rec_buff[7] && Ccar[27] == rec_buff[8]))
		return 7;
	else if((Ccar[28] == rec_buff[5] && Ccar[29] == rec_buff[6] && Ccar[30] == rec_buff[7] && Ccar[31] == rec_buff[8])) //匹配
		return 8;
	else
		return 0;
}
uint8_t Vpipei()
{
	if((Vcar[0] == rec_buff[5] && Vcar[1] == rec_buff[6] && Vcar[2] == rec_buff[7] && Vcar[3] == rec_buff[8])) 
		return 1;
	else if((Vcar[4] == rec_buff[5] && Vcar[5] == rec_buff[6] && Vcar[6] == rec_buff[7] && Vcar[7] == rec_buff[8])) 
		return 2;
	else if((Vcar[8] == rec_buff[5] && Vcar[9] == rec_buff[6] && Vcar[10] == rec_buff[7] && Vcar[11] == rec_buff[8]))
		return 3;
	else if((Vcar[12] == rec_buff[5] && Vcar[13] == rec_buff[6] && Vcar[14] == rec_buff[7] && Vcar[15] == rec_buff[8]))
		return 4;	 
	else if((Vcar[16] == rec_buff[5] && Vcar[17] == rec_buff[6] && Vcar[18] == rec_buff[7] && Vcar[19] == rec_buff[8])) 
		return 5;
	else if((Vcar[20] == rec_buff[5] && Vcar[21] == rec_buff[6] && Vcar[22] == rec_buff[7] && Vcar[23] == rec_buff[8])) 
		return 6;
	else if((Vcar[24] == rec_buff[5] && Vcar[25] == rec_buff[6] && Vcar[26] == rec_buff[7] && Vcar[27] == rec_buff[8]))
		return 7;
	else if((Vcar[28] == rec_buff[5] && Vcar[29] == rec_buff[6] && Vcar[30] == rec_buff[7] && Vcar[31] == rec_buff[8])) //匹配
		return 8;
	else
		return 0;
}
void rec_deal()
{
	if(rec_flag == 1)
	{
		if(TIM4->CNT > 15)
    {
			if(rec_buff[0] == 'C' && rec_buff[1] == 'N' && rec_buff[2] == 'B' && rec_buff[3] == 'R')
			{
				uint8_t a = Cpipei(); //a为匹配到的车的序数
				if(a != 0) //匹配  接要来要计算费用,车位恢复
				{
					uint8_t hour = rec_buff[16]*10+rec_buff[17] - Ctime[(a-1)*6]*10 - Ctime[(a-1)*6+1];
					uint8_t min = rec_buff[18]*10+rec_buff[19] - Ctime[(a-1)*6+2]*10 - Ctime[(a-1)*6+3];
					uint8_t sec = rec_buff[20]*10+rec_buff[21] - Ctime[(a-1)*6+4]*10 - Ctime[(a-1)*6+5];
					if(min != 0 || sec != 0) hour++;
					money = hour*CNBR;
					sprintf(send_buff, "CNBR:%c%c%c%c:%d:%.2f", Ccar[(a-1)*4], Ccar[(a-1)*4+1], Ccar[(a-1)*4+2], Ccar[(a-1)*4+3], hour, money);
					HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, strlen(send_buff), 50);
					CNBR_num--;
				}
				else //车库里未匹配到
				{
					Ccar[CNBR_num*4] = rec_buff[5];
					Ccar[CNBR_num*4+1] = rec_buff[6];
					Ccar[CNBR_num*4+2] = rec_buff[7];
					Ccar[CNBR_num*4+3] = rec_buff[8];
					Ctime[CNBR_num*6] = rec_buff[16];
					Ctime[CNBR_num*6+1] = rec_buff[17];
					Ctime[CNBR_num*6+2] = rec_buff[18];
					Ctime[CNBR_num*6+3] = rec_buff[19];
					Ctime[CNBR_num*6+4] = rec_buff[20];
					Ctime[CNBR_num*6+5] = rec_buff[21];
					CNBR_num++;
				}
			}
			else if(rec_buff[0] == 'V' && rec_buff[1] == 'N' && rec_buff[2] == 'B' && rec_buff[3] == 'R')
			{
				int a = Vpipei();
				if(a != 0) //匹配  接要来要计算费用
				{
					uint8_t hour = rec_buff[16]*10+rec_buff[17] - Vtime[(a-1)*6]*10 - Vtime[(a-1)*6+1];
					uint8_t min = rec_buff[18]*10+rec_buff[19] - Vtime[(a-1)*6+2]*10 - Vtime[(a-1)*6+3];
					uint8_t sec = rec_buff[20]*10+rec_buff[21] - Vtime[(a-1)*6+4]*10 - Vtime[(a-1)*6+5];
					if(min != 0 || sec != 0) hour++;
					money = hour*VNBR;
					sprintf(send_buff, "VNBR:%c%c%c%c:%d:%.2f", Vcar[(a-1)*4], Vcar[(a-1)*4+1], Vcar[(a-1)*4+2], Vcar[(a-1)*4+3], hour, money);
					HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, strlen(send_buff), 50);
					VNBR_num--;
				}
				else //车库里未匹配到
				{
					Vcar[(VNBR_num)*4] = rec_buff[5];
					Vcar[(VNBR_num)*4+1] = rec_buff[6];
					Vcar[(VNBR_num)*4+2] = rec_buff[7];
					Vcar[(VNBR_num)*4+3] = rec_buff[8];
					Vtime[CNBR_num*6] = rec_buff[16];
					Vtime[CNBR_num*6+1] = rec_buff[17];
					Vtime[CNBR_num*6+2] = rec_buff[18];
					Vtime[CNBR_num*6+3] = rec_buff[19];
					Vtime[CNBR_num*6+4] = rec_buff[20];
					Vtime[CNBR_num*6+5] = rec_buff[21];
					VNBR_num++;
				}
			}
			else
			{
				sprintf(send_buff, "Error");
				HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			}
			rec_flag = 0;
			count = 0;
		}	
		
//		uint8_t i;
////		for(i = 0; i < count; i++)
////			rec_buff[i] = 0;
		
	}
}

void lcd_show()
{
	rec_deal();
	if(B1_KEY() == 1)
		page = 3 - page;
	PWM();
	sprintf(text, "     fre = %dHz    ", fre);
	LCD_DisplayStringLine(Line9, (uint8_t *)text);
	if(page == 1)
	{
		sprintf(text, "       Data  ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "   CNBR:%d    ", CNBR_num);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "   VNBR:%d    ", VNBR_num);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
		IDLE = 8 - CNBR_num - VNBR_num;
		if(IDLE > 0)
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
		sprintf(text, "   IDLE:%d    ", IDLE);
		LCD_DisplayStringLine(Line7, (uint8_t *)text);
	}
	else if(page == 2)
	{
		if(B2_KEY() == 1)
		{
			VNBR = VNBR + 0.5;
			CNBR = CNBR + 0.5;
		}
		if(B3_KEY() == 1)
		{
			VNBR = VNBR - 0.5;
			CNBR = CNBR - 0.5;
		}
		sprintf(text, "       Para  ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "   CNBR:%.2f    ", CNBR);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "   VNBR:%.2f    ", VNBR);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
		sprintf(text, "                 ");
		LCD_DisplayStringLine(Line7, (uint8_t *)text);
	}
}
#endif
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		uint32_t cap = TIM2->CCR2;
		fre = 80000000 / 80 / cap;
		TIM2->CNT = 0;
	}
}