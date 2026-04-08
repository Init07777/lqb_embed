#include "headfile.h"

uint8_t rec_data, rec_flag = 0, count = 0;
char send_buff[20];
uint8_t rec_buff[20];
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
	{
//		HAL_UART_Transmit(huart, &rec_data, 1, 50); //发送已接收到的数据
		TIM4->CNT = 0;
		rec_flag = 1;
		rec_buff[count] = rec_data;
		count++;
		HAL_UART_Receive_IT(huart, &rec_data, 1);  //接受新的数据
	}
}

void uart_data_rec()
{
	if(rec_flag == 1)
	{
		if(TIM4->CNT > 15)  //判断接受已完成
		{
			//处理数据
			if(rec_buff[0] == 'l' && rec_buff[1] == 'a' && rec_buff[2] == 'n')
			{
				sprintf(send_buff, "lan\r\n");
				HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			}
			else if(rec_buff[0] == 'q' && rec_buff[1] == 'i' && rec_buff[2] == 'a' && rec_buff[3] == 'o')
			{
				sprintf(send_buff, "qiao\r\n");
				HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			}
			else if(rec_buff[0] == 'b' && rec_buff[1] == 'e' && rec_buff[2] == 'i')
			{
				sprintf(send_buff, "bei\r\n");
				HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			}
			else 
			{
				sprintf(send_buff, "Error!\r\n");
				HAL_UART_Transmit(&huart1, (uint8_t *)send_buff, sizeof(send_buff), 50);
			}
			rec_flag = 0;
			int i;
			for(i = 0; i < count; i++)
				rec_buff[i] = 0;
			count = 0;
		}
	}
}
