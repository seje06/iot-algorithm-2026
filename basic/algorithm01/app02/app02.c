//p22. 중앙값

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>



int median3(int a, int b, int c)
{
	if (a >= b)
	{
		if (b >= c)
		{
			return b;
		}
		else if (a <= c)
		{
			return a;
		}

		return c;
	}
	else if (a > c)
	{
		return a; //b가 제일크고, a가 두번째니까
	}
	else if (b > c)
	{
		return c; //b가 제일크고, c가 두번째니까
	}
	else
	{
		return b; //c가 제일크고, b가 두번째니까
	}
}

int main(void)
{
	int a, b, c;
	printf("세 정수의 중앙값을 리턴.\n");
	printf("a > "); scanf(" %d", &a);
	printf("b > "); scanf(" %d", &b);
	printf("c > "); scanf(" %d", &c);
	printf("중앙값은 %d", median3(a, b, c));
	return 0;
}