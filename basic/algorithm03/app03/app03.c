
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

unsigned long long factorial_iter(int n);

int main(void)
{
	int x;
	int result;

	while (1)
	{
		printf("정수 입력 > "); scanf("%d", &x);
		if (x <= 0) break;

		result = factorial_iter(x);
		printf("%d! = %llu\n", x, result);
	}

	return 0;
}

unsigned long long factorial_iter(int n)
{
	unsigned long long result = 1;

	for (int i = 2; i <= n; i++)
	{
		result *= i;
	}

	return result;
}
