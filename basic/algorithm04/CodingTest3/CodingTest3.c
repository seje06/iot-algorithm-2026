#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>


int recurSum(int n)
{
	if (n == 0) return 0;

	return n + recurSum(n - 1);
}

int main(void)
{
	int n = 6;
	puts("숫자를 입력하시오.");
	scanf("%d", &n);

	printf("정답 => %d", recurSum(n));

	return 0;
}