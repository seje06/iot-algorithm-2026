#pragma once


#ifndef ___IntStack
#define ___IntStack

#define _STACK_ERROR_CODE -1

typedef struct
{
	int max; 
	int ptr;
	int* stk;
} IntStack;


int Initialize(IntStack* st, int max);

int Push(IntStack* st, int x);

int Pop(IntStack* st, int* x);

int Peek(const IntStack* st, int* x);

void Clear(IntStack* st);

int Capacity(const IntStack* st);

int Size(const IntStack* st);

int IsEmpty(const IntStack* st);

int IsFull(const IntStack* st);

int Search(const IntStack* st, int x);

int Print(const IntStack* st);

int Terminate(IntStack* st);

#endif