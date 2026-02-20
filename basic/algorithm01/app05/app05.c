

#include <stdio.h>

int main(void)
{
	unsigned long counter = 0;
	int prime_cnt = 0;

	for (int n = 2; n <= 1000; n++)
	{
		int i;
		for (i = 2; i < n; i++)
		{
			counter++;
			if (n % i == 0)
			{
				break;
			}
		}
		if (n == i)
		{
			prime_cnt += 1;
			printf("%d\n", n); // 소수값 출력
		}
	}
	printf("%u\n", prime_cnt);
	printf("%lu\n", counter);

	return 0;
}