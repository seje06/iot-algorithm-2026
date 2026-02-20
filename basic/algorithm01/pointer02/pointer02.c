#include <stdio.h>

void change(int* p);

int main(void)
{
	int num = 10;
	change(&num);
	printf("num = %d\n", num);

	return 0;
}

void change(int* p)
{
	*p = 300;
}

// 일반 변수 전달 복사