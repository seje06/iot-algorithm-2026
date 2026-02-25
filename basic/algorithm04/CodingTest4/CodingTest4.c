#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
	char name[20];
	int grade;
}Student;

void InputData(int n, Student* st)
{
	for (int i = 0; i < n; i++)
	{
		scanf(" %s %d", st[i].name, &st[i].grade);
		
	}
}

Student* MergeSort(int start, int end)
{
	Student* leftSt;
	Student* rightSt;

	Student* ret;

	if (end > 0)
	{
		leftSt = MergeSort(start, end / 2);
		rightSt = MergeSort(end / 2 + 1, end);
	}
	
	
	if (start == end)
	{
		ret = malloc(sizeof(Student));
		ret[0] = st[end];
		return ret;
	}
	
	int lIdx = start;
	int rIdx = end / 2 + 1;
	int isL = 1;

	while (1)
	{
		if (lIdx > end / 2 || rIdx > end) break;

		if (isL)
		{
			if (leftSt[lIdx].grade < rightSt[rIdx].grade)
			{
				Student temp = leftSt[lIdx];
				leftSt[lIdx] = rightSt[rIdx];
				rightSt[rIdx] = temp;
				
			}
		}
		else
		{

		}
		
	}
	
}

Student* st;

int main(void)
{
	//Student* st;
	int n;
	puts("학생 수를 입력하시오.");
	scanf("%d", &n);
	st = calloc(n, sizeof(Student));

	puts("이름과 점수를 입력하시오.");
	InputData(n, st);

	for (int i = 0; i < n; i++)
	{
		int isSwap = 0;
		for (int j = n - 1; j > i; j--)
		{
			if (st[j - 1].grade < st[j].grade)
			{
				Student temp = st[j];
				st[j] = st[j - 1];
				st[j - 1] = temp;
				isSwap = 1;
			}
		}
		if (!isSwap) break;
	}

	printf(" 정답 : %s %d", st[0].name, st[0].grade);

	free(st);

	return 0;
}