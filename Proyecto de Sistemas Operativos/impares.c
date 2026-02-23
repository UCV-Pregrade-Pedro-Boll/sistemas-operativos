#include <stdio.h>
int main(void)
{
	int a;
	while(fscanf(stdin, "%d", &a) != EOF)
	{
		if(a % 2 != 0)
		{
			printf("IMPAR\n");
		}
		else
		{
		  printf("NO IMPAR\n");
		}
	}
	return 0;
}
