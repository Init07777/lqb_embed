#include <REGX52.H>
#include "lcd1602.h"
#include "Delaytime.h"
#include "UART.h"


void main()
{
	UartInit();
	LCD_Init();
	while(1)
	{
		
	}
}

void UART_Routine() interrupt 4
{
	static unsigned char c = 1;
	if(RI == 1) // judge that whether  data has been received
	{
		LCD_ShowHexNum(1, c, SBUF, 1);
		RI = 0;
		c++;
	}
}
