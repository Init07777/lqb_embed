#include "headfile.h"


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

float adc_get()
{
	HAL_ADC_Start(&hadc1);
	return HAL_ADC_GetValue(&hadc1) * 3.3 /4096;
}
uint8_t B1_state = 10, B1_laststate = 10, B4_state = 10, B4_laststate = 10, result;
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
uint8_t page = 1;
char text[20];
float record, V;
void lcd_show()
{
	V = adc_get();
	if(B1_KEY() == 1)
		page = 3 - page;
	if(B4_KEY() == 1)
	{
		record = V;
		eeprom_write(0, (uint8_t)(V*100));
	}
	if(page == 1)
	{
		sprintf(text, "        DATA  ");
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     VR38:%.2fV   ", V);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
	}
	else if(page == 2)
	{
		sprintf(text, "        PARA  ");
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text, "     VR38:%.2fV   ", record);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
	}
}

