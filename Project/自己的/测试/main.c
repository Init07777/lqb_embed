#include <REGX52.H>
#include "MatrixKey.h"
#include "LCD1602.h"
#include "Delaytime.h"

unsigned char key;

void main()
{
	LCD_Init();
	while(1)
	{
		key = MatrixKey();
		if(key)
		{
			LCD_ShowNum(1, 1, key, 2);
			Delaytime(2000);
		}
	}
}
