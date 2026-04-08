#include <REGX52.H>
#include "Nixie.h"
#include "Delaytime.h"

unsigned char day, hour, min, sec = 0;
void main()
{
	while(1)
	{
		if(sec == 59) 
		{
			sec = 0;
			
			if(min == 59)
			{
				min = 0;
				
				if(hour == 23)
				{
					hour = 0;
					
					if(day == 99)
						day = 0;
					else day++;
				}
				else hour++;
			}
			else min++;
		}
		else sec++;
		
		Nixie(7, sec / 10);
		Nixie(8, sec % 10);
		
		Nixie(5, min / 10);
		Nixie(6, min % 10);
		
		Nixie(3, hour / 10);
		Nixie(4, hour % 10);
		
		Nixie(1, day / 10);
		Nixie(2, day % 10 + 1);
		Delaytime(1000);
	}
}