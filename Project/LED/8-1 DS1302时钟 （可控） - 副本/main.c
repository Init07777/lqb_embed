#include <REGX52.H>
#include "DS1302.h"
#include "Delaytime.h"
#include "Key.h"
#include "LCD1602.h"

typedef unsigned char u8;typedef unsigned int u16;

u8 keynum;
u8 mode = 1;
u8 select = 0;
u8 month[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
u8 unitnum[7] = {100, 12, 0, 7, 24, 60, 60};

void display_array_time();
void TimeShow();
void TimeSet();
u8 isLeapYear(u8);

void main()
{
	LCD_Init();
	DS1302_Init(); 
	DS1302_SetTime();
	LCD_ShowString(1, 1, "  -  -  -");
	LCD_ShowString(2, 1, "  :  :");
	while(1)
	{
		keynum = Key();
		if(keynum == 1)
			if(mode == 1)
			{
				mode = 0;
				P2 = 0xFF;
			}
			else
			{				
				mode = 1;
				DS1302_SetTime();
				P2 = 01;
			}
		switch(mode) 
		{
			case 1: TimeShow();
			case 0: TimeSet();
		}
	}
}

void TimeShow()
{
	DS1302_ReadTime();    //read the time inside the chip into the array
	display_array_time(); //display the array as time
}

void Timeset()
{
	u8 unit;
	keynum = Key();
	if(keynum)
	{
		if(keynum == 2) select++;
		select %= 7;
		LCD_ShowNum(2, 10, select, 1);
		switch(select)
		{
			case 0: LCD_ShowString(2, 11, "year  "); break;
			case 1: LCD_ShowString(2, 11, "month "); break;
			case 2: LCD_ShowString(2, 11, "date  "); break;
			case 3: LCD_ShowString(2, 11, "day   "); break;
			case 4: LCD_ShowString(2, 11, "hour  "); break;
			case 5: LCD_ShowString(2, 11, "minute"); break;
			case 6: LCD_ShowString(2, 11, "second"); break;
		}
		if(keynum == 3 | keynum ==4)
		{
			if(keynum == 3) unit = 10;
			else unit = 1;
			
			if(select != 2) 
				DS1302_Time[select] = (DS1302_Time[select] + unit) % unitnum[select];
			else //modify the number of days
			{
				if(isLeapYear(DS1302_Time[0]))
				{
					month[1]++;
					DS1302_Time[2] = (DS1302_Time[2] + unit) % month[DS1302_Time[1] - 1];
					month[1]--;
				}
				else
					DS1302_Time[2] = (DS1302_Time[2] + unit) % month[DS1302_Time[1] - 1];
			}
		}
	}
	display_array_time();
}
	
u8 isLeapYear(u8 year) 
{
	if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) return 1; 
	else	return 0; 
}

void display_array_time()
{
	LCD_ShowNum(1, 1, DS1302_Time[0], 2);
	LCD_ShowNum(1, 4, DS1302_Time[1], 2);
	LCD_ShowNum(1, 7, DS1302_Time[2], 2);		
	//LCD_ShowNum(1, 10, DS1302_Time[3], 1);
	switch(DS1302_Time[3])
	{
		case 1: LCD_ShowString(1, 10, "Mon");   break;
		case 2: LCD_ShowString(1, 10, "Tues");	break;
		case 3:	LCD_ShowString(1, 10, "Wed");   break;
		case 4:	LCD_ShowString(1, 10, "Thurs"); break;
		case 5:	LCD_ShowString(1, 10, "Fri");   break;
		case 6:	LCD_ShowString(1, 10, "Sat");   break;
		case 7:	LCD_ShowString(1, 10, "Sun");   break;
	}				
	LCD_ShowNum(2, 1, DS1302_Time[4], 2);
	LCD_ShowNum(2, 4, DS1302_Time[5], 2);
	LCD_ShowNum(2, 7, DS1302_Time[6], 2);
}

//void Timeset()
//{
//	u8 unit;
//	key = MatrixKey();
//	if(key)
//	{
//		switch(key)
//		{
//			case 1: select++;
//			case 2: select--;
//		}
//		select %= 7;
//		if(key == 1)
//		{
//			if(select == 6) select = 0;
//			else select++;
//		}
//		if(key == 2)
//		{
//			if(select == 0) select = 6;
//			else select--;
//		}
//		LCD_ShowNum(2, 10, select, 1);
//		switch(select)
//		{
//			case 0: LCD_ShowString(2, 11, "year  "); break;
//			case 1: LCD_ShowString(2, 11, "month "); break;
//			case 2: LCD_ShowString(2, 11, "date  "); break;
//			case 3: LCD_ShowString(2, 11, "day   "); break;
//			case 4: LCD_ShowString(2, 11, "hour  "); break;
//			case 5: LCD_ShowString(2, 11, "minute"); break;
//			case 6: LCD_ShowString(2, 11, "second"); break;
//		}
//		if(key == 3 | key ==4)
//		{
//			if(key == 3) unit = 10;
//			else unit = 1;
//			
//			if(select != 2) 
//				DS1302_Time[select] = (DS1302_Time[select] + unit) % unitnum[select];
//			else //modify the number of days
//			{
//				if(isLeapYear(DS1302_Time[0]))
//				{
//					month[1]++;
//					DS1302_Time[2] = (DS1302_Time[2] + unit) % month[DS1302_Time[1] - 1];
//					month[1]--;
//				}
//				else
//					DS1302_Time[2] = (DS1302_Time[2] + unit) % month[DS1302_Time[1] - 1];
//			}
//		}
//	}
//	display_array_time();
//	DS1302_SetTime();
//}

//void TimeSet()
//{
//	u8 select = 0;
////	TimeShow();
//	while(key != 10) //sealed off
//	{
//		key = MatrixKey();
//		if(key)
//		{
//			if(key == 1) 
//			{
//				if(select == 6) select = 0;
//				else select++;
//			}
//			if(key == 2) 
//			{
//				if(select == 0) select = 6;
//				else	select--;
//			}
//			switch(select)
//			{
//				case 0: LCD_ShowString(2, 11, "year           "); break;
//				case 1: LCD_ShowString(2, 11, "month           "); break;
//				case 2: LCD_ShowString(2, 11, "date         "); break;
//				case 3: LCD_ShowString(2, 11, "day         "); break;
//				case 4: LCD_ShowString(2, 11, "hour          "); break;
//				case 5: LCD_ShowString(2, 11, "minute          "); break;
//				case 6: LCD_ShowString(2, 11, "second        "); break;
//			}
//			if(key == 3) //modify ten digit
//			{
//				switch(select)
//				{
//					case 0: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 10) % 100;
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//					case 1: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 10) % 12;
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//					case 2: //at this time, DS1302_Time[select] is the currect day of this month
//					{
//						if(isLeapYear(DS1302_Time[0])) 
//						{
//							month[1]++;
//							DS1302_Time[select] = (DS1302_Time[select] + 10) % month[DS1302_Time[1] - 1];
//							month[1]--;
//						}
//						else 
//							DS1302_Time[select] = (DS1302_Time[select] + 10) % month[DS1302_Time[1] - 1];
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//					case 3: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 1) % 7; //day
////						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//						switch(DS1302_Time[3])
//						{
//							case 1:
//								LCD_ShowString(1, 10, "Mon");
//								break;
//							case 2:
//								LCD_ShowString(1, 10, "Tues");
//								break;
//							case 3:
//								LCD_ShowString(1, 10, "Wed");
//								break;
//							case 4:
//								LCD_ShowString(1, 10, "Thurs");
//								break;
//							case 5:
//								LCD_ShowString(1, 10, "Fri");
//								break;
//							case 6:
//								LCD_ShowString(1, 10, "Sat");
//								break;
//							case 7:
//								LCD_ShowString(1, 10, "Sun");
//								break;
//						}	
//					}
//					case 4: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 10) % 24;
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//					case 5: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 10) % 60;
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//					case 6: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 10) % 60;
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//				}
//			}
//			if(key == 4) //modify individual digit
//			{
//				switch(select)
//				{
//					case 0: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 1) % 100;
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//					case 1: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 1) % 12;
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//					case 2: //at this time, DS1302_Time[select] is the currect day of this month
//					{
//						if(isLeapYear(DS1302_Time[0])) 
//						{
//							month[1]++;
//							DS1302_Time[select] = (DS1302_Time[select] + 1) % month[DS1302_Time[1] - 1];
//							month[1]--;
//						}
//						else 
//							DS1302_Time[select] = (DS1302_Time[select] + 1) % month[DS1302_Time[1] - 1];
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//					case 3: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 1) % 7; //day
////						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//						switch(DS1302_Time[3])
//						{
//							case 1:
//								LCD_ShowString(1, 10, "Mon");
//								break;
//							case 2:
//								LCD_ShowString(1, 10, "Tues");
//								break;
//							case 3:
//								LCD_ShowString(1, 10, "Wed");
//								break;
//							case 4:
//								LCD_ShowString(1, 10, "Thurs");
//								break;
//							case 5:
//								LCD_ShowString(1, 10, "Fri");
//								break;
//							case 6:
//								LCD_ShowString(1, 10, "Sat");
//								break;
//							case 7:
//								LCD_ShowString(1, 10, "Sun");
//								break;
//						}	
//					}
//					case 4: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 1) % 24;
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//					case 5: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 1) % 60;
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//					case 6: 
//					{
//						DS1302_Time[select] = (DS1302_Time[select] + 1) % 60;
//						LCD_ShowNum(2, 1, DS1302_Time[select], 2);
//					}
//				}
//			}
//		}
//		
//	}
//	LCD_ShowString(2, 11, "now             "); //clear the string
//}
//	