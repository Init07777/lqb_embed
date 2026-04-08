#include <REGX52.H>

void UartInit(void)		//9600bps@11.03MHz
{
	PCON |= 0x80;		//????????SMOD
	SCON = 0x50;		// be admitted to receive
	
	TMOD &= 0x0F;		//?????1???
	TMOD |= 0x20;		//?????1?8???????
	TL1 = 0xFA;		//??????
	TH1 = 0xFA;		//????????
	ET1 = 0;		//?????1??
	TR1 = 1;		//?????1
	EA = 1;     //interrupt
	ES = 1;
}

void UART_SendByte(unsigned char Byte)
{
	SBUF = Byte;
	while(TI == 0);
	TI = 0;
}

// interrept
//void UART_Routine() interrupt 4
//{
//	static unsigned char c = 1;
//	if(RI == 1) // judge that whether  data has been received
//	{
//		LCD_ShowHexNum(1, c, SBUF, 1);
//		RI = 0;
//		c++;
//	}
//}