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

double VOL_GET()
{
	HAL_ADC_Start(&hadc1);
	return HAL_ADC_GetValue(&hadc1) * 3.3 / 4096;
}

uint8_t lcd_page = 1, price = 10, temp_price = 10;
char text[20];
float weight;  
void lcd_show()
{
	weight = VOL_GET();
	if(B1_KEY() == 1)
	{
		if(lcd_page == 1)
		{
			lcd_page = 2;
			
			
		}
		else if(lcd_page == 2) //单价界面转数据界面
		{
			lcd_page = 1;
			
			
			
			price = temp_price;
			e2prom_write(0, price);
		}
		LCD_Clear(Black);
	}
	if(lcd_page == 1)
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
		
		sprintf(text, "        DATA");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "       Pri:%d", price);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "       Wei:%.1f", weight);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text, "       Tot:%.1f", price * weight);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
	}
	if(lcd_page == 2)
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
		
		sprintf(text, "       PRICE");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "        %d", temp_price);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		if(B2_KEY() == 1)
		{
			LCD_Clear(Black);
			temp_price = temp_price + 5;
			if(temp_price == 45) 
				temp_price = 5;
		}
		if(B3_KEY() == 1)
		{
			LCD_Clear(Black);
			temp_price = temp_price - 5;
			if(temp_price == 0) 
				temp_price = 40;
		}
	}
}

void e2prom_write(uint8_t address, uint8_t data)
{
	I2CStart();
	I2CSendByte(0xa0);
	I2CWaitAck();
	I2CSendByte(address);
	I2CWaitAck();
	I2CSendByte(data);
	I2CWaitAck();
	I2CStop();
	HAL_Delay(20);
}
uint8_t e2prom_read(uint8_t address)
{
	I2CStart();
	I2CSendByte(0xa0);
	I2CWaitAck();
	I2CSendByte(address);
	I2CWaitAck();
	I2CStop();
	
	I2CStart();
	I2CSendByte(0xa1);
	I2CWaitAck();
	uint8_t data = I2CReceiveByte();
	I2CSendNotAck();
	I2CStop();
	
	return data;
}