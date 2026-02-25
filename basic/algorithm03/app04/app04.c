
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

int callCnt = 0;

void recur(int n)
{
	callCnt++;
	if (n > 0)
	{
		recur(n - 1);
		printf("%d\n", n);
		recur(n - 2);
	}
}

int main(void)
{
	int x;
	
	while (1)
	{
		printf("정수 입력 > "); scanf("%d", &x);

		if (x <= 0)break;
		callCnt = 0;
		recur(x);
		printf("함수 총 호출 횟수 : %d\n\n", callCnt);
	}

	return 0;
}