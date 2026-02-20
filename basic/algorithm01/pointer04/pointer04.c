#include <stdio.h>

// 변수를 전달해서 값 전환
void swap1(int* a, int* b)
{
	int temp = *a;
	*a = *b;
	*b = temp;
}

void swap2(int** a, int** b)
{
	int* temp = *a;
	*a = *b;
	*b = temp;
}	

int main(void)
{
	int x = 25, y = 52;
	int* px = &x;
	int* py = &y;

	printf("swap1() 호출 전 : x = %d, y = %d\n", x, y);
	swap1(&x, &y);
	printf("swap1() 호출 후 : x = %d, y = %d\n", x, y);

	int* px = &x;
	int* py = &y;

	printf("포인터변수로 변경 전 x = %d, y = %d, *px = %d, *py = %d\n", x, y, *px, *py);
	swap2(&px, &py);
	printf("포인터변수로 변경 전 x = %d, y = %d, *px = %d, *py = %d\n", x, y, *px, *py);

	return 0;
}

