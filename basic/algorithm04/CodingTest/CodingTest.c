#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#define EXIT_AND_LOG(log, returnVal) {printf("%s", log); exit(returnVal);}

#pragma region 스택 매크로
#define DEFINE_STACK(structName, dataType)            \
													  \
typedef struct 								          \
{													  \
	dataType* value;								  \
	int maxCount;									  \
	int currentCount;								  \
} structName;										  \
													  \
int Init_##structName(structName* stk, int maxCount)				  \
{													  \
	if (stk == NULL) return 0;						  \
													  \
	stk->value = calloc(maxCount+1, sizeof(dataType));	  \
	stk->maxCount = maxCount;						  \
	stk->currentCount = 0;							  \
													  \
	return 1;										  \
}													  \
													  \
int IsFull_##structName(structName* stk)								  \
{													  \
	if (stk == NULL) EXIT_AND_LOG("stk is Null in IsFull()",1);						  \
													  \
	return stk->currentCount >= stk->maxCount;		  \
}													  \
													  \
int IsEmpty_##structName(structName* stk)								  \
{													  \
	if (stk == NULL) EXIT_AND_LOG("stk is Null in Empty()",1)						  \
													  \
	return stk->currentCount <= 0;					  \
}													  \
													  \
int Push_##structName(structName* stk, dataType value)					  \
{													  \
	if (stk == NULL) return 0;						  \
	if (IsFull_##structName(stk)) return 0;						  \
													  \
	stk->value[stk->currentCount++] = value;		  \
													  \
	return 1;										  \
}													  \
													  \
int Pop_##structName(structName* stk)									  \
{													  \
	if (stk == NULL) return 0;						  \
	if (IsEmpty_##structName(stk)) return 0;						  \
													  \
	stk->currentCount--;							  \
    return 1;                                                  \
}													  \
													  \
int Top_##structName(structName* stk, dataType* value)					  \
{													  \
	if (stk == NULL) return 0;						  \
	if (IsEmpty_##structName(stk)) return 0;						  \
													  \
	*value = stk->value[stk->currentCount - 1];		  \
													  \
	return 1;										  \
}													  \
													  \
int Clear_##structName(structName* stk)								  \
{													  \
	if (stk == NULL) return 0;						  \
													  \
	stk->currentCount = 0;							  \
													  \
	return 1;										  \
}													  \
													  \
void Release_##structName(structName* stk)                         \
{													  \
	if (stk == NULL) return;						  \
													  \
	free(stk->value);										  \
}


#pragma endregion

DEFINE_STACK(StringStack, char)

int main(void)
{
	StringStack stk;
	Init_StringStack(&stk, 5);

	char str[] = "hello";

	for (int i = 0; i < stk.maxCount; i++)
	{
		if (!Push_StringStack(&stk, str[i])) EXIT_AND_LOG("Failed Push", 1);
	}

	for (int i = 0; i < stk.maxCount; i++)
	{
		if (!Top_StringStack(&stk, &str[i])) EXIT_AND_LOG("Failed Top", 1);
		if (!Pop_StringStack(&stk))EXIT_AND_LOG("Failed Pop", 1);
	}

	printf("답 : %s", str);
	Release_StringStack(&stk);

	return 0;
}