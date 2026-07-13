#include "LinkedList.h"

#include <stdio.h>
#include <stdlib.h>

#pragma warning(disable:4996)

int Compare(void* one, void* other);

int main(int argc, char* argv[]) {
	LinkedList linkedList;
	Long object;
	Node* index;
	Long ret;
	Node* (*indexes);
	Long count;
	Long i = 0;

	//1. Create
	Create(&linkedList);

	//2. AppendFromHead
	object = 10;
	index = AppendFromHead(&linkedList, &object, sizeof(Long));
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("2. %ld\n\n", ret);

	//3. InsertBefore
	object = 20;
	index = InsertBefore(&linkedList, index, &object, sizeof(Long));
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("3. %ld\n\n", ret);

	//4. InsertAfter
	object = 30;
	index = InsertAfter(&linkedList, index, &object, sizeof(Long));
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("4. %ld\n\n", ret);

	//5. AppendFromTail
	object = 40;
	index = AppendFromTail(&linkedList, &object, sizeof(Long));
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("5. %ld\n\n", ret);

	//6. LinearSearchUnique
	object = 30;
	index = LinearSearchUnique(&linkedList, &object, Compare);
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("6. %ld\n\n", ret);

	//7. Delete
	index = Delete(&linkedList, index);
	if (index == NULL)
	{
		printf("7. 지워졌습니다.\n\n");
	}

	//8. AppendFromTail
	object = 40;
	index = AppendFromTail(&linkedList, &object, sizeof(Long));
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("8. %ld\n\n", ret);

	//9. LinearSearchDuplicate
	object = 40;
	LinearSearchDuplicate(&linkedList, &object, &indexes, &count, Compare);
	printf("9.");
	while (i < count)
	{
		GetAt(&linkedList, indexes[i], &ret, sizeof(Long));
		printf(" %ld", ret);
		i++;
	}
	printf("\n\n");

	//10. Move
	index = Move(&linkedList, indexes[0]);
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("10. %ld\n\n", ret);

	if (indexes != NULL)
	{
		free(indexes);
	}

	//11. First
	index = First(&linkedList);
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("11. %ld\n\n", ret);

	//12. Next
	index = Next(&linkedList);
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("12. %ld\n\n", ret);

	//13. Previous
	index = Previous(&linkedList);
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("13. %ld\n\n", ret);

	//14. Last
	index = Last(&linkedList);
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("14. %ld\n\n", ret);

	//15. DeleteFromHead
	index = DeleteFromHead(&linkedList);
	if (index == NULL)
	{
		printf("15. 지워졌습니다.\n\n");
	}

	//16. DeleteFromTail
	index = DeleteFromTail(&linkedList);
	if (index == NULL)
	{
		printf("16. 지워졌습니다.\n\n");
	}

	//17. DeleteAllItems
	DeleteAllItems(&linkedList);
	printf("17. %ld\n\n", linkedList.length);

	//18~19. AppendFromHead
	object = 10;
	index = AppendFromHead(&linkedList, &object, sizeof(Long));
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("18. %ld\n", ret);
	
	object = 20;
	index = AppendFromHead(&linkedList, &object, sizeof(Long));
	GetAt(&linkedList, index, &ret, sizeof(Long));
	printf("19. %ld\n\n", ret);

	//20. Destroy
	Destroy(&linkedList);

	return 0;
}

int Compare(void* one, void* other) {
	Long* one_ = (Long*)one;
	Long* other_ = (Long*)other;
	int ret;

	if (*one_ > *other_)
	{
		ret = 1;
	}
	else if (*one_ == *other_)
	{
		ret = 0;
	}
	else
	{
		ret = -1;
	}

	return ret;
}