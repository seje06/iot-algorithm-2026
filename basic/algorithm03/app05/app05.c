
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include "IntStack.h"

void recur(int n)
{
	IntStack stk;
	Initialize(&stk, 100);
Top:
	if (n > 0)
	{
		recur(n - 1);
		printf("%d\n", n);
		//recur(n - 2);
		n = n - 2;
		goto Top;
	}

	if (!IsEmpty(&stk))
	{
		Pop()
	}
}

int main(void)
{
	int x;

	while (1)
	{
		printf("정수 입력 > "); scanf("%d", &x);

		if (x <= 0)break;

		recur(x);
	}

	return 0;
}