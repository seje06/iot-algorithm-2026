#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
	int max;
	int num;
	int front;
	int rear;
	int* que;
} IntQueue;


int Initialize(IntQueue* qu, int max)
{
	qu->num = qu->front = qu->rear = 0;
	if ((qu->que = calloc(max, sizeof(int))) == NULL)
	{
		qu->max = 0;
		return -1;
	}
	qu->max = max;

	return 0;
}

int Enque(IntQueue* qu, int x)
{
	if (qu->num >= qu->max)
	{
		return -1;
	}
	else
	{
		qu->num++;
		qu->que[qu->rear] = x;
		qu->rear++;
		if (qu->rear == qu->max)
		{
			qu->rear = 0;
		}
	}
	return 0;
}

int Deque(IntQueue* qu, int* x)
{
	if (qu->num <= 0)
	{
		return -1;
	}
	else
	{
		qu->num--;
		*x = qu->que[qu->front];
		qu->front++;

		if (qu->front == qu->max)
		{
			qu->front = 0;
		}
	}
	return 0;
}

int Peek(const IntQueue* qu, int* x)
{
	if (qu->num <= 0)
	{
		return -1;
	}

	*x = qu->que[qu->front];
	return 0;
}

void Clear(IntQueue* qu)
{
	qu->num = qu->front = qu->rear = 0;
}

int Capacity(const IntQueue* qu)
{
	return qu->max;
}

int Size(const IntQueue* qu)
{
	return qu->num;
}

int IsEmpty(const IntQueue* qu)
{
	return qu->num <= 0;
}

int IsFull(const IntQueue* qu)
{
	return qu->num >= qu->max;
}

int Search(const IntQueue* qu, int x)
{
	for (int i = 0; i < qu->num; i++)
	{
		int idx = (qu->front + i) % qu->max;
		if (qu->que[idx] == x) return idx;
	}
	return -1;
}

void Print(const IntQueue* qu)
{
	for (int i = 0; i < qu->num; i++)
	{
		printf("%d ", qu->que[(qu->front + i) % qu->max]);
	}
	printf("\n");
}

void Terminate(IntQueue* qu)
{
	if (qu->que != NULL)
	{
		free(qu->que);
	}

	qu->max = qu->num = qu->front = qu->rear = 0;
}


int main(void)
{
	IntQueue qu;
	Initialize(&qu, 10);

	int n = 6;
	puts("숫자를 입력하시오.");
	scanf("%d", &n);

	int i;
	for (int i = 0; i < n; i++)
	{
		Enque(&qu, i + 1);
	}

	i = 2;
	int x;
	while (Size(&qu))
	{
		Deque(&qu, &x);
		if (i % 2 != 0)
		{
			Enque(&qu, x);
		}
		i++;
	}

	printf("입력 %d -> 결과 %d", n, x);
}