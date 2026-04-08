#include "headfile.h"

#define V_DD 3.3
float GET_VOL()
{
	return HAL_ADC_GetValue(&hadc2) * 3.3 / 4096;
}

#ifndef _KEY_SCAN_
#define _KEY_SCAN_
uint8_t B1_state = 10, B1_laststate = 10, B2_state = 10, B2_laststate = 10, B3_state = 10, B3_laststate = 10, B4_state = 10, B4_laststate = 10, KEY_VALUE = 10;  

uint8_t B1_KEYSCAN() //PB0
{
	B1_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(B1_state == 0 && B1_laststate == 1) KEY_VALUE = 1;
	else  KEY_VALUE = 0;
	B1_laststate = B1_state;
	return KEY_VALUE;
}
uint8_t B2_KEYSCAN() //PB1
{
	B2_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);
	if(B2_state == 0 && B2_laststate == 1) KEY_VALUE = 1;
	else  KEY_VALUE = 0;
	B2_laststate = B2_state;
	return KEY_VALUE;
}
uint8_t B3_KEYSCAN() //PB2
{
	B3_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
	if(B3_state == 0 && B3_laststate == 1) KEY_VALUE = 1;
	else  KEY_VALUE = 0;
	B3_laststate = B3_state;
	return KEY_VALUE;
}
uint8_t B4_KEYSCAN() //PA0
{
	B4_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
	if(B4_state == 0 && B4_laststate == 1) KEY_VALUE = 1;
	else  KEY_VALUE = 0;
	B4_laststate = B4_state;
	return KEY_VALUE;
}
#endif

char text[20]; float k = 0.1;uint8_t LED_ON = 1;
RTC_TimeTypeDef sTime0, sTime1; //sTime0是显示出来的，sTime1是待确定的
RTC_DateTypeDef sDate ;

#ifndef _LCD_SHOW_
#define _LCD_SHOW_
void LCD_SHOW1() //显示第一个界面
{
	sprintf(text, "   V1:%.2fV", GET_VOL());
	HAL_ADC_Start(&hadc2);
	LCD_DisplayStringLine(Line2, (uint8_t *)text);
	
//	if(GET_VOL() > V_DD * k)
//		LED_ON = 1;
	
	sprintf(text, "   k:%.1f", k);       //改变k值
	LCD_DisplayStringLine(Line3, (uint8_t *)text);
	
	if(LED_ON)  sprintf(text, "   LED:ON ");    
	else sprintf(text, "   LED:OFF");    
	LCD_DisplayStringLine(Line4, (uint8_t *)text);
	
	HAL_RTC_GetTime(&hrtc, &sTime0, RTC_FORMAT_BIN);
	sTime1 = sTime0;
	HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
	sprintf(text, "   T:%2d-%2d-%2d", sTime0.Hours, sTime0.Minutes, sTime0.Seconds);     //显示时间
	LCD_DisplayStringLine(Line5, (uint8_t *)text);
}

uint8_t bit = 1;  //1调节时，2调节分，3调节秒
void LCD_SHOW2()
{
	sprintf(text, "      Setting       ");
	LCD_DisplayStringLine(Line3, (uint8_t *)text);
	
	sprintf(text, "      %d-%d-%d      ", sTime1.Hours, sTime1.Minutes, sTime1.Seconds);  //显示时间
	LCD_DisplayStringLine(Line6, (uint8_t *)text);
	
	if(B3_KEYSCAN()) bit++;
	if(bit == 4) bit = 1;
	
	if(B4_KEYSCAN())
	{
		if(bit == 1) //调节小时
			sTime1.Hours = (sTime1.Hours + 1) % 24;
		else if(bit == 2)
			sTime1.Minutes = (sTime1.Minutes + 1) % 60;
		else if(bit == 3)
			sTime1.Seconds = (sTime1.Seconds + 1) % 60;
	}
}
#endif


uint8_t LED_FLAG;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(LED_ON == 1)
	{	
		if(GET_VOL() > V_DD * k)
		{
			if(htim->Instance == TIM2)
				LED_FLAG = 1 - LED_FLAG;
		}
		else  //报警状态下，当电压小于预设值时，确保灯关上
		{	
//			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
//			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
//			
//			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);  为什么会闪？因为中断函数里不能执行这些函数！！！
			LED_FLAG = 0;
		}
	}
}

uint8_t rec_data; uint8_t rec_buff[20];
uint8_t count = 0, rec_flag = 0;
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
	{
		TIM3->CNT = 0;
		rec_flag = 1;
		rec_buff[count] = rec_data;
		count++;
		HAL_UART_Receive_IT(huart, &rec_data, 1);
	}
}
char tran_buff[20];
void uart_rec()
{
	if(TIM3->CNT > 15)
	{
		if(rec_buff[0] == 'k' && rec_buff[1] == '0' && rec_buff[2] == '.'  && ('1' <= rec_buff[3] && rec_buff[3] <= '9') && rec_buff[4] == '\\' && rec_buff[5] == 'n')
		{
			k = (rec_buff[3] - '0') / 10.0;
			eeprom_write(1, k);
			sprintf(tran_buff, "ok\n");
			HAL_UART_Transmit(&huart1, (uint8_t *)tran_buff, sizeof(tran_buff), 50);
		}
		rec_flag = 0;
		int i;
		for(i = 0; i < count; i++) 
			rec_buff[i] = 0;
		count = 0;
		
	}
}



#ifndef EEPROM
#define EEPROM
void eeprom_write(uint8_t address, uint8_t data)
{
	I2CStart();
	I2CSendByte(0xa0);  //0为写入，1为读取
	I2CWaitAck();
	I2CSendByte(address);
	I2CWaitAck();
	I2CSendByte(data);
	I2CWaitAck();
	I2CStop();
	
	HAL_Delay(20);
}

uint8_t eeprom_read(uint8_t address)
{
	I2CStart();
	I2CSendByte(0xa0);
	I2CWaitAck();
	I2CSendByte(address);
	I2CWaitAck();
	I2CStop();
	
	I2CStart();
	I2CSendByte(0xa1); //0为写入，1为读取
	I2CWaitAck();
	uint8_t data = I2CReceiveByte();
	I2CSendNotAck();   //因为只接受一次数据，故主机不发送回应
	I2CStop();
	return data;
}
//0为写入，1为读取
#endif






