#include <REGX52.H>
#include "Delaytime.h"
#include "Nixie.h"

void main()
{
	int i,j;
	while(1)
		for(i=1;i<=8;i++)
			for(j=0;j<=9;j++)
				{
					Nixie(i,j);
					Delaytime(100);
				}
}



