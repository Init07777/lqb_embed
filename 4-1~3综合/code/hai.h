#ifndef _HAI_H
#define _HAI_H

void LCD_SHOWLINE1();
void LCD_SHOWLINE2();
double VOL_GET(ADC_HandleTypeDef *hadc);
void LCD_SHOWLINE3();
void LCD_SHOWLINE4();

uint8_t B1_KEY_SCAN();
uint8_t B2_KEY_SCAN();

#endif
