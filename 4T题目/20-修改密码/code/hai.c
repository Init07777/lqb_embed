#include "headfile.h"
#ifndef IRRELATIVE
#define IRRELATIVE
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

uint8_t s1 = 10, s2 = 10, result;
uint8_t B1_KEY()
{
	s1 = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
	if(s1 == 0 && s2 == 1)
		result = 1;
	else
		result = 0;
	s2 = s1;
	return result;
}
#endif
uint8_t page = 1;
float vol;
char text[20];
uint8_t password[]= {0, 1, 2};
uint8_t word_flag = 1;  //1为待输入第一位

uint8_t num_judge()
{
	if(vol < 1.5)
		return 0;
	else if(vol > 2.5)
		return 2;
	else 
		return 1;
}

uint8_t is_5s_flag;
void lcd_show()
{
	HAL_ADC_Start(&hadc2);
	vol = 3.3 / 4096 * HAL_ADC_GetValue(&hadc2);
	if(page == 1)
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
		
		sprintf(text, "        Lock     ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "      Pass Word  ");
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		#ifndef PAG1_INPUT
		#define PAG1_INPUT
		if(B1_KEY() == 1) //输入界面输入密码
		{
			if(word_flag == 1)
			{
				password[0] = num_judge();
				word_flag = 2;
			}
			else if(word_flag == 2)
			{
				password[1] = num_judge();
				word_flag = 3;
			}
			else if(word_flag == 3)
			{
				password[2] = num_judge();
				word_flag = 1;
				if(password[0] == eeprom_read(0) && 
					 password[1] == eeprom_read(1) && 
				   password[2] == eeprom_read(2))  //密码正确进入修改界面
				{
					page = 2;
					TIM2->CNT = 0;
					is_5s_flag = 1;
				}					
			}
		}
		#endif
		if(word_flag == 1)
		{
			sprintf(text, "        %d * *     ", num_judge());
			LCD_DisplayStringLine(Line4, (uint8_t *)text);
		}
		else if(word_flag == 2)
		{
			sprintf(text, "        %d %d *     ", password[0], num_judge());
			LCD_DisplayStringLine(Line4, (uint8_t *)text);
		}
		else if(word_flag == 3)
		{
			sprintf(text, "        %d %d %d     ", password[0], password[1], num_judge());
			LCD_DisplayStringLine(Line4, (uint8_t *)text);
		}
	}
	else if(page == 2)
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
		if(is_5s_flag == 1)
			if(TIM2->CNT > 50000)
			{
				page = 1;
				word_flag = 1;
				
				is_5s_flag = 0;
			}
			
		sprintf(text, "        Set     ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text, "       Change  ");
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		#ifndef PAGE2_INPUT
		#define PAGE2_INPUT
		if(B1_KEY() == 1) //进行密码修改操作
		{
			is_5s_flag = 0;
			if(word_flag == 1)
			{
				password[0] = num_judge();
				word_flag = 2;
			}
			else if(word_flag == 2)
			{
				password[1] = num_judge();
				word_flag = 3;
			}
			else if(word_flag == 3) //输入该位之后密码修改就完成了，接下来要进入界面1
			{
				password[2] = num_judge();
				word_flag = 1;
				page = 1;
				
				eeprom_write(0, password[0]);
				eeprom_write(1, password[1]);
				eeprom_write(2, password[2]);
			}
		}
		#endif
		if(word_flag == 1)
		{
			sprintf(text, "        %d * *     ", num_judge());
			LCD_DisplayStringLine(Line4, (uint8_t *)text);
		}
		else if(word_flag == 2)
		{
			sprintf(text, "        %d %d *     ", password[0], num_judge());
			LCD_DisplayStringLine(Line4, (uint8_t *)text);
		}
		else if(word_flag == 3)
		{
			sprintf(text, "        %d %d %d     ", password[0], password[1], num_judge());
			LCD_DisplayStringLine(Line4, (uint8_t *)text);
		}
		
		
		
		
		
	}
}
