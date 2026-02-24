
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

unsigned long long factorial(unsigned long long n);

int main(void)
{
	int x =1;
	unsigned long long result = 0;

	while (x)
	{
		printf("정수 입력 > "); scanf("%d", &x);

		result = factorial(x);

		printf("%d 팩토리얼 => %zu\n", x, result);
	}
	return 0;
}

unsigned long long factorial(unsigned long long n)
{
	if (n == 1) return 1;

	return n * factorial(n - 1);
}
