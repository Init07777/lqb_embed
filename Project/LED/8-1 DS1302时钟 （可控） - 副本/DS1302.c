#include <REGX52.H>

sbit DS1302_SCLK = P3 ^ 6;
sbit DS1302_IO = P3 ^ 4;
sbit DS1302_CE = P3 ^ 5;

#define DS1302_second 0x80
#define DS1302_minute 0x82
#define DS1302_hour   0x84
#define DS1302_date   0x86
#define DS1302_month  0x88
#define DS1302_year   0x8C
#define DS1302_day    0x8A
#define DS1302_wp    	0x8E	//write protect

unsigned char DS1302_Time[] = {24, 10, 12, 6, 23, 59, 57};

void DS1302_Init()
{
	DS1302_CE = 0;
	DS1302_SCLK = 0;
}

void DS1302_WriteByte(unsigned char Command, Data)
{
	unsigned char i;
	
	DS1302_CE = 1;  //start input
	
	for(i = 0;i < 8;i++)  //write the command
	{
		DS1302_IO = Command & (0x01 << i);
		DS1302_SCLK = 1;  //write in the rising edge(0 to 1)
		DS1302_SCLK = 0;
	}
	for(i = 0;i < 8;i++)  //write the data
	{
		DS1302_IO = Data & (0x01 << i);
		DS1302_SCLK = 1;  //write in the rising edge(0 to 1)
		DS1302_SCLK = 0;
	}
	DS1302_CE = 0;  //stop input
}
	
unsigned char DS1302_ReadByte(unsigned char Command)
{
	unsigned char i, Data = 0;
	Command |= 0x01;   /*change the command of write to the command of read
	                     the least digit of read command is 1*/
	DS1302_CE = 1;  	//start input
	for(i = 0;i < 8;i++)  //write the command
	{
		DS1302_IO = Command & (0x01 << i);
		DS1302_SCLK = 0;  //read in the descending edge(1 to 0)
		DS1302_SCLK = 1;  //
	}
	for(i = 0; i < 8; i++)  //read the data
	{
		DS1302_SCLK = 1;  //write in the rising edge(0 to 1)
		DS1302_SCLK = 0;
		if(DS1302_IO)   //the read value store in IO
			Data |= (0x01 << i); 
	}
	DS1302_CE = 0;  //stop input
	return Data;
}

unsigned char BCD_into_Decimal(unsigned char BCD)
{
	return BCD / 16 * 10 + BCD % 16;
}

unsigned char Decimal_into_BCD(unsigned char Decimal)
{
	return Decimal / 10 * 16 + Decimal % 10;
}

void DS1302_SetTime()
{
	DS1302_WriteByte(DS1302_wp, 0x00); //close the write protect to write
	
	DS1302_WriteByte(DS1302_year, Decimal_into_BCD(DS1302_Time[0]));
	DS1302_WriteByte(DS1302_month, Decimal_into_BCD(DS1302_Time[1]));
	DS1302_WriteByte(DS1302_date, Decimal_into_BCD(DS1302_Time[2]));
	DS1302_WriteByte(DS1302_day, Decimal_into_BCD(DS1302_Time[3]));
	DS1302_WriteByte(DS1302_hour, Decimal_into_BCD(DS1302_Time[4]));
	DS1302_WriteByte(DS1302_minute, Decimal_into_BCD(DS1302_Time[5]));
	DS1302_WriteByte(DS1302_second, Decimal_into_BCD(DS1302_Time[6]));

	DS1302_WriteByte(DS1302_wp, 0x80); //start the write protect
}

void DS1302_ReadTime()
{
	unsigned char temp;
	
	temp = DS1302_ReadByte(DS1302_year);
	DS1302_Time[0] = BCD_into_Decimal(temp);
	temp = DS1302_ReadByte(DS1302_month);
	DS1302_Time[1] = BCD_into_Decimal(temp);
	temp = DS1302_ReadByte(DS1302_date);
	DS1302_Time[2] = BCD_into_Decimal(temp);
	temp = DS1302_ReadByte(DS1302_day);
	DS1302_Time[3] = BCD_into_Decimal(temp);
	temp = DS1302_ReadByte(DS1302_hour);
	DS1302_Time[4] = BCD_into_Decimal(temp);
	temp = DS1302_ReadByte(DS1302_minute);
	DS1302_Time[5] = BCD_into_Decimal(temp);
	temp = DS1302_ReadByte(DS1302_second);
	DS1302_Time[6] = BCD_into_Decimal(temp);
}

