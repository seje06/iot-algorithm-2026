#include <stdio.h>

int main(void)
{
	int i = 0;

start:
	printf("i = %d\n", i);
	i++;

	if (1 < 5) goto start;
}