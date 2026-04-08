#include <REGX52.H>
#include "Timer0.h"
#include "lcd1602.h"

typedef unsigned char u8;
typedef unsigned int u16;

u8 sec, min, hour = 0;
u16 day = 0;  //Maximum memorable 9999 days
void main()
{
	Timer0_Init();
	LCD_Init();
	LCD_ShowString(1, 1, "Day:");
	LCD_ShowString(1, 10, "Hour:");
	LCD_ShowString(2, 1, "Min:");
	LCD_ShowString(2, 10, "Sec:");
	while(1)
	{
		if(sec == 60) 
		{
			sec = 0;
			min++;
			if(min == 60)
			{
				min = 0;
				hour++;
				if(hour == 24)
				{
					hour = 0;
					day++;
					if(day == 100)
						day = 0;
				}
			}
		}
		LCD_ShowNum(1, 5, day, 4);
		LCD_ShowNum(1, 15, hour, 2);
		LCD_ShowNum(2, 5, min, 2);
		LCD_ShowNum(2, 15, sec, 2);
	}
}

void Timer0() interrupt 1
{
	
  static u16 i = 0;
	i++;
	TH0 = 0xFC;
	TL0 = 0x69;
	if(i == 1000)
	{
		i = 0;
		sec++;
	}
}
