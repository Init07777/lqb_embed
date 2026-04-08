#include <REGX52.H>
#include "Delaytime.h"
#include "MatrixKey.h"
#include "LCD1602.h"

unsigned char key;
void main()
{
	LCD_Init();
	LCD_ShowString(1, 1, "wxx");
	while(1)
	{
		key = MatrixKey();
		if(key)
		{
			LCD_ShowNum(2,1,key,2);	
		}
	}
}