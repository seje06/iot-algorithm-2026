
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void)
{
	int prime[500];
	int prime_cnt = 0;
	unsigned long counter = 0;
	prime[prime_cnt++] = 2;

	for (int n = 3; n <= 1000; n += 2)
	{
		int i;
		for (i = 1; i < prime_cnt; i++)
		{
			counter++;

			if (n % prime[i] == 0)
			{
				break;
			}
		}
		if (prime_cnt == i)
		{
			prime[prime_cnt++] = n;
		}
	}

	//출력은 따로
	for (int i = 0; i < prime_cnt; i++)
	{
		printf("%d\n", prime[i]);
	}
	printf("%u\n", prime_cnt);
	printf("%lu\n", counter);

	return 0;
}