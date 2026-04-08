#include <REGX52.H>
#include "Delaytime.h"
#include "UART.h"

typedef unsigned char u8;
typedef unsigned int u16;

u8 a = 1;

void main()
{
	UartInit();	
	while(1)
	{
		UART_SendByte(a); // the first received data is 01? 
		Delaytime(1000);
		a++;
	}
}
