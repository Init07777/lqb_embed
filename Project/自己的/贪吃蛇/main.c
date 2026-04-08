#include <REGX52.H>
#include "MatrixKey.h"
#include "lcd1602.h"
#include "Delaytime.h"

typedef unsigned char u8;
typedef unsigned int u16;

void main()
{
	u8 x, y = 0;
	u8 is = 0; //when is equal to 1 means pengzhuang
	u8 key = 0;
	while(1)
	{
		key = MatrixKey();
		if(key)
		{
			LCD_Init();
			if(key == 2) // to up
				if(y == 1) is = 1;
				else y = 3 - y;
			else if(key == 7) // to right
				if(x == 16) is = 1;
				else x++;
			else if(key == 10) // to down
				if(y == 2) is = 1;
				else y = 3 - y;  
			else if(key == 5)  // to left
				if(x == 1) is = 1;
				else x--;
			
			else if(key == 6)  // still
			{
				LCD_ShowString(y, x, "o");
				while(1)
				{
					key = MatrixKey();
					if(key) break;
				}
			}
			
			if(is)
			{
				is = 0;
				
				LCD_ShowString(y, x, "o");
				LCD_Init();
				while(1)
				{
					key = MatrixKey();
					if(key) break;
				}
			}
			LCD_ShowString(y, x, "o");
			
		}
	}
}
