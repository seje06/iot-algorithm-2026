#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <memory.h>

static char* memo[30];
int callcnt = 0;
void recur(int n) 
{
	for (int i = 0; i < 30; i++)
	{
		memo[i] = calloc(2048, 1);
		memset(memo[i], '\0', 2048);
	}

	if (memo[n + 1][0] != '\0')
	{
		printf("%s", memo[n + 1]);
	}
	else
	{
		if (n > 0)
		{
			recur(n - 1);
			printf("%d\n", n);
			recur(n - 2);
			sprintf(memo[n + 1], "%s%d\n%s", memo[n], n, memo[n - 1]);
		}
		else
		{
			strcpy(memo[n + 1], "");
		}
		callcnt++;
	}
}

int main(void)
{
	int x;

	while (1)
	{
		printf("정수 입력 > "); scanf("%d", &x);

		if (x <= 0) break;

		callcnt = 0;
		recur(x);

		printf("\n\n콜카운트 : %d \n", callcnt);
	}

	for (int i = 0; i < 30; i++)
	{
		free(memo[i]);
	}

	return 0;
}