#include "headfile.h"

uint8_t B1_state = 10, B1_laststate = 10, B2_state = 10, B2_laststate = 10, result;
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



uint8_t state;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
		state = 1 - state;
}
char text[20];
uint8_t page = 1;
int num = 7;
void lcd_show()
{
	if(B1_KEY() == 1)
	{
		if(num == 10 && page == 1)
			page = 2;
		else if(num == 10 && page == 2)
		{
			page = 1;
			num = 0;
		}
		else if(num != 10)
		{
			num++;
			page = 1;
			eeprom_write(0, num);
		}
		
	}
	if(B2_KEY() == 1)
	{
		if(num == 0 && page == 1)
			page = 2;
		else if(num == 0 && page == 2)
		{
			page = 1;
			num = 10;
		}
		else if(num != 0)
		{
			num--;
			page = 1;
			eeprom_write(0, num);
		}
	}
	if(page == 1)
	{
		sprintf(text, "        DATA  ");
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "      Number:%d   ", num);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	}
	else if(page == 2)
	{
		sprintf(text, "      UNNORMAL   ");
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, state);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
	}
}
void eeprom_write(uint8_t address, uint8_t data)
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
uint8_t eeprom_read(uint8_t address)
{
	I2CStart();
	I2CSendByte(0x01);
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




