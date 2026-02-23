
#define _CRT_SECURE_NO_WARNINGS

#define EXIT_AND_LOG(log, returnVal) {printf("%s", log); return returnVal;}

#include <stdio.h>
#include "IntStack.h"



int main(void)
{
	IntStack st;

	if (Initialize(&st, 10) == _STACK_ERROR_CODE) return -1;

	while (1)
	{
		int menu, x;
		printf("현재 데이터수 : %d / %d\n", Size(&st), Capacity(&st));
		printf("(1)푸시, (2)팝, (3)피크, (4)출력, (5)검색, (6)클리어, (0) 종료 > "); scanf("%d", &menu);

		if (menu == 0) break;

		switch (menu)
		{
		case 1:
			if(IsFull(&st)) EXIT_AND_LOG("\a 스택이 꽉찼습니다.", -1)
			printf("데이터 입력 > "); scanf("%d", &x);
			if (Push(&st, x) == _STACK_ERROR_CODE) EXIT_AND_LOG("\a 오류: 푸시 실패", -1)

			break;
		case 2:
			if (IsEmpty(&st)) EXIT_AND_LOG("\a 스택이 비어있습니다.", -1);
			if (Pop(&st, &x) == _STACK_ERROR_CODE) EXIT_AND_LOG("\a오류: 팝 실패!")
			else
			{
				printf("팝 데이터는 %d\n", x);
			}
		case 3:
			if(Peek(&st,&x)==_STACK_ERROR_CODE) EXIT_AND_LOG("\a 오류: 피크 실패", -1)
			else
			{
				printf("피크 데이터는 %d\n", x);
			}
			break;
		case 4:
			Print(&st);
			break;
		case 5:
			printf("검색할 수 입력 > "); scanf("%d", &x);
			int res = Search(&st, x);
			if (res == _STACK_ERROR_CODE) EXIT_AND_LOG("\a 오류: 검색 실패", -1);

			printf("검색 결과 : st[%d] => %d\n", res, st.stk[res]);
			break;
		case 6:
			Clear(&st);
			puts("스택 클리어!");
			break;
		}
	}

	if(Terminate(&st) == _STACK_ERROR_CODE) return -1;

	return 0;
}