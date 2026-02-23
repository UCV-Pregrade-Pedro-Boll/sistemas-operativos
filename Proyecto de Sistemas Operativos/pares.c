#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int a;
	while(fscanf(stdin, "%d", &a) != EOF)
	{
		if(a % 2 == 0)
		{
			printf("PAR\n");
			a=a/0;
		//	int arr[1];
		//	int i;
		//	for(i=0;;i++)
		//	{int b=arr[i+1];}
		}
		else
		{
		  printf("NO PAR\n");
		}
	}
	return 0;
}
