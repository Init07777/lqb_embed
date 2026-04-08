#include <REGX52.H>
#include "LCD1602.h"
#include "DS1302.h"

typedef unsigned char u8;

void main()
{
	LCD_Init();
	DS1302_Init();
	DS1302_SetTime();
	LCD_ShowString(1, 1, "  -  -  -");
	LCD_ShowString(2, 1, "  :  :");
	while(1)
	{
		DS1302_ReadTime();
		
		LCD_ShowNum(1, 1, DS1302_Time[0], 2);
		LCD_ShowNum(1, 4, DS1302_Time[1], 2);
		LCD_ShowNum(1, 7, DS1302_Time[2], 2);
//		LCD_ShowNum(1, 10, DS1302_Time[3], 1);
		switch(DS1302_Time[3])
		{
			case 1:
				LCD_ShowString(1, 10, "Mon");
				break;
			case 2:
				LCD_ShowString(1, 10, "Tues");
				break;
			case 3:
				LCD_ShowString(1, 10, "Wed");
				break;
			case 4:
				LCD_ShowString(1, 10, "Thurs");
				break;
			case 5:
				LCD_ShowString(1, 10, "Fri");
				break;
			case 6:
				LCD_ShowString(1, 10, "Sat");
				break;
			case 7:
				LCD_ShowString(1, 10, "Sun");
				break;
		}
		LCD_ShowNum(2, 1, DS1302_Time[4], 2);
		LCD_ShowNum(2, 4, DS1302_Time[5], 2);
		LCD_ShowNum(2, 7, DS1302_Time[6], 2);
	}	

}
