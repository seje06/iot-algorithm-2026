// 검색 알고리즘

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

int search(const int[], int, int);

int main(void)
{
	int nx, ky;
	puts("선형 검색!");
	printf("요소 개수 > "); scanf("%d", &nx);
	int* x = calloc(nx, sizeof(int));

	for (int i = 0; i < nx; i++)
	{
		printf("x[%d] >", i); scanf("%3d", &x[i]);
	}
	
	//검색 시작!
	printf("검색 값 > "); scanf("%d", &ky);

	int idx = search(x, nx, ky);
	if (idx == -1)
	{
		puts("찾는 값이 없습니다.");
	}
	else
	{
		printf("%d은(는) x[%d]에 있습니다.\n", ky, idx);
	}

	free(x);

	return 0;
}

int search(const int a[], int n, int key)
{
	int i = 0;
	while (1)
	{
		if (i == n)
		{
			break;
		}
		if (a[i] == key)
		{
			return i;
		}
		i++;
	}

	return -1;
}
