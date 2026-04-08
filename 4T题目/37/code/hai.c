#include "headfile.h"

uint8_t rec_data, rec_flag = 0;
uint8_t flag = 0, Fnum = 0, Nnum = 0;
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1){
		rec_flag = 1;
		if(rec_data == '^') flag = 1;
		else if(rec_data == '*')flag = 2;
		else if(rec_data == '#')flag = 3;
		else if(rec_data == '&')flag = 4;
		else flag = 5;
		HAL_UART_Receive_IT(&huart1, &rec_data, 1);
	}
	
}

void deal(){
	if(rec_flag){
		rec_flag = 0;
		if(flag == 1) {
		
			
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
			HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_8);
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
			Fnum++;
			
		}
		else if(flag == 2) {
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
			HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_9);
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
			Fnum++;
			
		}
		else if(flag == 3) {
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
			HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_10);
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
			Fnum++;
			
		}
		else if(flag == 4) {
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 1);
			HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_11);
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, 0);
			Fnum++;
			
		}
		else if(flag == 5) {
			Nnum++;
			HAL_UART_Transmit(&huart1, (uint8_t*)"error\r\n", sizeof("error\r\n"), 50);
			
		}
	}
}