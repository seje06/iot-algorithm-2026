#pragma once

#ifndef ___IntQueue
#define ___IntQueue


typedef struct
{
	int max;
	int num;
	int front;
	int rear;
	int* que;
} IntQueue;

int Initialize(IntQueue* qu, int max);

int Enque(IntQueue* qu, int x);

int Deque(IntQueue* qu, int* x);

int Peek(const IntQueue* qu, int* x);

void Clear(IntQueue* qu);

int Capacity(const IntQueue* qu);

int Size(const IntQueue* qu);

int IsEmpty(const IntQueue* qu);

int IsFull(const IntQueue* qu);

int Search(const IntQueue* qu, int x);

void Print(const IntQueue* qu);

void Terminate(IntQueue* qu);

#endif