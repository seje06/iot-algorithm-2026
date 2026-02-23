#include <stdio.h>
#include <stdlib.h>
#include "IntStack.h"

int Initialize(IntStack* st, int max)
{
	st->ptr = 0;
	if ((st->stk = calloc(max, sizeof(int))) == NULL)
	{
		st->max = 0;
		return _STACK_ERROR_CODE;
	}
	st->max = max;

	return 0;
}

int Push(IntStack* st, int x)
{
	if (st->ptr >= st->max)
	{
		return _STACK_ERROR_CODE;
	}

	st->stk[st->ptr] = x;
	st->ptr++;

	return 0;
}

int Pop(IntStack* st, int* x)
{
	if (st->ptr <= 0)
	{
		return _STACK_ERROR_CODE;
	}

	st->ptr--;
	*x = st->stk[st->ptr];

	return 0;
}

int Peek(const IntStack* st, int* x)
{
	if (st->ptr <= 0)
	{
		return _STACK_ERROR_CODE;
	}

	*x = st->stk[st->ptr - 1];

	return 0;
}

void Clear(IntStack* st)
{
	st->ptr = 0;
}

int Capacity(const IntStack* st)
{
	return st->max;
}

int Size(const IntStack* st)
{
	return st->ptr;
}

int IsEmpty(const IntStack* st)
{
	return st->ptr == 0;
}

int IsFull(const IntStack* st)
{
	return st->ptr == st->max;
}

int Search(const IntStack* st, int x)
{
	for (int i = st->ptr - 1; i >= 0; i--)
	{
		if (st->stk[i] == x)
		{
			return i;
		}
	}

	return _STACK_ERROR_CODE;
}

int Print(const IntStack* st)
{
	for (int i = 0; i < st->ptr; i++)
	{
		printf("%d > ", st->stk[i]);
	}
	printf("\n");
}

int Terminate(IntStack* st)
{
	if (st == NULL) return _STACK_ERROR_CODE;

	if (st->stk != NULL)
	{
		free(st->stk);
	}
	st->max = st->ptr = 0;
	return 0;
}
