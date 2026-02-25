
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

Student* st;

Student* MergeSort(int start, int end)
{
	Student* leftSt = NULL;
	Student* rightSt = NULL;

	Student* ret;
	ret = calloc(end - start +1, sizeof(Student));
	if (end == start)
	{
		//free(leftSt); free(rightSt);
		ret[0] = st[end];
		return ret;
	}

	int mid = (start + end) / 2;
	leftSt = MergeSort(start, mid);
	rightSt = MergeSort(mid + 1, end);

	int lIdx = 0;
	int rIdx = 0;
	int retIdx = 0;

	while (1)
	{
		if (lIdx > mid - start && rIdx > end - (mid+1))
		{
			free(leftSt); free(rightSt);
			break;
		}
		else if (lIdx > mid - start)
		{
			ret[retIdx++] = rightSt[rIdx++];
			continue;
		}
		else if (rIdx > end - (mid + 1))
		{
			ret[retIdx++] = leftSt[lIdx++];
			continue;
		}

		if (leftSt[lIdx].grade < rightSt[rIdx].grade)
		{
			ret[retIdx++] = rightSt[rIdx++];
		}
		else
		{
			ret[retIdx++] = leftSt[lIdx++];
		}
	}

	return ret;
}


int main(void)
{
	//Student* st;
	int n;
	puts("학생 수를 입력하시오.");
	scanf("%d", &n);
	st = calloc(n, sizeof(Student));

	puts("이름과 점수를 입력하시오.");
	InputData(n, st);

	/*for (int i = 0; i < n; i++)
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
	}*/

	Student* mergedSt = MergeSort(0, n - 1);
	free(st);
	st = mergedSt;

	printf(" 정답 : %s %d", st[0].name, st[0].grade);

	free(st);

	return 0;
}
