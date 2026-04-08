#include <REGX52.H>
#include "Delaytime.h"
#include "MatrixKey.h"
#include "LCD1602.h"
#include <REGX52.H>

typedef unsigned char u8;

u8 comparearray(u8 [4], u8 [4], u8);
void judge(u8);
u8 key;
u8 a[] = {5, 2, 0, 1, 3, 1, 4}; // store the correct password
u8 c[] = {2, 0, 0, 4, 0, 9, 0, 5};
u8 b[16];              // store the input password
u8 i, j= 0;              // number of digits entered
u8 is = 0;             // judge and countdown
u8 p[16];              // the customize password

void main()
{
	while(1)
	{
		LCD_Init();
		while(1)
		{
			LCD_ShowString(1, 1, "Password:");
			key = MatrixKey();
			//judge();
			if(key == 16) 
			{
				i = 0;
				break;  //break
			}
			if(key)
			{
				if(key == 10) key = 0;
				if(key < 10)
				{
					if(key == 10) key = 0;
					b[i] = key;
					LCD_ShowNum(2, i + 1, key, 1);
					i++;
				}
				else if(key == 11) //customize the password
				{
					for(i = 0;; i++)
					{
						key = MatrixKey();
						if(key)
						{
							if(key == 12)
								break;
							else
								p[i] = key;
						}
					}
					LCD_Init();
					LCD_ShowString(1, 1, "Customize the");
					LCD_ShowString(2, 1, "password OK!");
				}
				else if(key == 15) //确认
				{
					if(comparearray(a, b, i)) // the password is right
					{
						LCD_ShowString(1, 10, "1Right!");
						Delaytime(1000);
						LCD_Init();
						LCD_ShowString(1, 1, "Countdown:");
								
						LCD_ShowNum(2, 1, 5, 1);Delaytime(1000);
						LCD_ShowNum(2, 1, 4, 1);Delaytime(1000);
						LCD_ShowNum(2, 1, 3, 1);Delaytime(1000);
						LCD_ShowNum(2, 1, 2, 1);Delaytime(1000);
						LCD_ShowNum(2, 1, 1, 1);Delaytime(1000);
						LCD_ShowNum(2, 1, 0, 1);Delaytime(1000);
								
						LCD_Init();
							
						LCD_ShowString(1, 1, "WXX love DJP!");
						LCD_ShowString(2, 1, "DJP love WXX!");
						Delaytime(3000);
						LCD_Init();
						i = 0;
						
							/*LCD_ShowString(1, 1, "Countdown:");
								for(i = 5; i <= 0; i--)
								{
									Delaytime(1000);
									LCD_ShowNum(2, 1, i, 1);
								}
								LCD_Init();
								while(i < 0)
								LCD_ShowString(1, 1, "WXX like DJP!");*/
					}
					else if(comparearray(b, c, i))
					{
						LCD_ShowString(1, 10, "2Right!");
						Delaytime(1000);
						LCD_Init();
								
						LCD_ShowString(1, 1, "WXX's birthday:");
						LCD_ShowString(2, 1, "2004.09.05!");
						Delaytime(3000);
						LCD_Init();
						i = 0;
					}
					else if(comparearray(p, c, i))
					{
						LCD_ShowString(2, 1, "3Right!");
						Delaytime(1000);
						LCD_Init();
						LCD_ShowString(1, 1, "Customization is");
								
						for(j = 0;j < i; j++)
							LCD_ShowNum(2, j + 1, p[j], 1);
						Delaytime(3000);
						LCD_Init();
						i = 0;
					}
					else 	
					{
						LCD_ShowString(1, 11, "Error!");
						i = 0;
						Delaytime(2000);
						break;
					}
				}
			}
		}
	}
}
	
u8 comparearray(u8 a[4], u8 b[4],u8 length)
{
	u8 i, is;
	for(i = 0, is = 1; i<length; i++)
		if(a[i] != b[i]) is = 0;
	return is;
}

//void judge(u8 key)
//{
//	if(key == 16) 
//	{
//		i = 0;
//		break;  //break
//	}
//	if(key)
//	{
//		if(key == 10) key = 0;
//		if(key < 10)
//		{
//			if(key == 10) key = 0;
//			b[i] = key;
//			LCD_ShowNum(2, i + 1, key, 1);
//			i++;
//		}
//		else if(key == 11) //customize the password
//		{
//			for(i = 0;; i++)
//			{
//				key = MatrixKey();
//				if(key)
//				{
//					if(key == 12)
//						break;
//					else
//						p[i] = key;
//				}
//			}
//			LCD_Init();
//			LCD_ShowString(1, 1, "Customize the");
//			LCD_ShowString(2, 1, "password OK!");
//		}
//		else if(key == 15) //确认
//		{
//			if(comparearray(a, b, i)) // the password is right
//			{
//				LCD_ShowString(1, 10, "1Right!");
//				Delaytime(1000);
//				LCD_Init();
//				LCD_ShowString(1, 1, "Countdown:");
//						
//				LCD_ShowNum(2, 1, 5, 1);Delaytime(1000);
//				LCD_ShowNum(2, 1, 4, 1);Delaytime(1000);
//				LCD_ShowNum(2, 1, 3, 1);Delaytime(1000);
//				LCD_ShowNum(2, 1, 2, 1);Delaytime(1000);
//				LCD_ShowNum(2, 1, 1, 1);Delaytime(1000);
//				LCD_ShowNum(2, 1, 0, 1);Delaytime(1000);
//						
//				LCD_Init();
//					
//				LCD_ShowString(1, 1, "WXX love DJP!");
//				LCD_ShowString(2, 1, "DJP love WXX!");
//				Delaytime(3000);
//				LCD_Init();
//				i = 0;
//				
//					/*LCD_ShowString(1, 1, "Countdown:");
//						for(i = 5; i <= 0; i--)
//						{
//							Delaytime(1000);
//							LCD_ShowNum(2, 1, i, 1);
//						}
//						LCD_Init();
//						while(i < 0)
//						LCD_ShowString(1, 1, "WXX like DJP!");*/
//			}
//			else if(comparearray(b, c, i))
//			{
//				LCD_ShowString(1, 10, "2Right!");
//				Delaytime(1000);
//				LCD_Init();
//						
//				LCD_ShowString(1, 1, "WXX's birthday:");
//				LCD_ShowString(2, 1, "2004.09.05!");
//				Delaytime(3000);
//				LCD_Init();
//				i = 0;
//			}
//			else if(comparearray(p, c, i))
//			{
//				LCD_ShowString(2, 1, "3Right!");
//				Delaytime(1000);
//				LCD_Init();
//				LCD_ShowString(1, 1, "Customization is");
//						
//				for(j = 0;j < i; j++)
//					LCD_ShowNum(2, j + 1, p[j], 1);
//				Delaytime(3000);
//				LCD_Init();
//				i = 0;
//			}
//			else 	
//			{
//				LCD_ShowString(1, 11, "Error!");
//				i = 0;
//				Delaytime(2000);
//				break;
//			}
//		}
//	}
//}
