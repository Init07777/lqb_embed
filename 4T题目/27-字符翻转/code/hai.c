#include "headfile.h"
uint8_t f, n;
void led(uint8_t led)
{
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
	HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_8 << (led - 1));
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	f++;
}

char  send_buff[] = "error\r\n";	
uint8_t rec_data;
uint8_t rec_flag = 0;
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
	{
		rec_flag = 1;
		HAL_UART_Receive_IT(&huart1, &rec_data, 1);
	}
}

void rec_deal()
{
	if(rec_flag == 1)
	{
		if(rec_data == '^')
			led(1);
		else if(rec_data == '*')
			led(2);
		else if(rec_data == '#')
			led(3);
		else if(rec_data == '&')
			led(4);
		else 
		{
			HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, strlen(send_buff), 50);
			n++;
		}
		rec_flag = 0;
	}
}
char text[20];
void lcd_show()
{
	sprintf(text, "       RX:%c   ", rec_data);
	LCD_DisplayStringLine(Line3, (uint8_t *)text);
	sprintf(text, "     Fnum:%d   ", f);
	LCD_DisplayStringLine(Line4, (uint8_t *)text);
	sprintf(text, "     Nnum:%d   ", n);
	LCD_DisplayStringLine(Line5, (uint8_t *)text);
}







