//Main.c
#include "Array.h"
#include <stdio.h>
#include <memory.h>

int Compare(void* one, void* other);

int main(int argc, char* argv[]) {
	Array array;
	Long object;
	Long index;
	Long ret;
	Long i = 0;
	Long(*indexes);
	Long count;
	Array one;
	Array other;

	//1. Create
	Create(&array, 3, sizeof(Long));
	printf("할당량 : %ld, 사용량 : %ld\n\n", array.capacity, array.length);

	//2~4. Store
	object = 10;
	index = Store(&array, 0, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n", index + 1, ret);

	object = 30;
	index = Store(&array, 1, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n", index + 1, ret);

	object = 20;
	index = Store(&array, 2, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n\n", index + 1, ret);

	//5~6. Insert
	object = 50;
	index = Insert(&array, 1, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n", index + 1, ret);

	object = 60;
	index = Insert(&array, 3, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n\n", index + 1, ret);

	//7. SelectionSort
	SelectionSort(&array, sizeof(Long), Compare);
	while (i < array.length)
	{
		GetAt(&array, i, &ret, sizeof(Long));
		printf("%ld ", ret);
		i++;
	}
	printf("\n\n");

	//8. BinarySearchUnique
	object = 30;
	index = BinarySearchUnique(&array, &object, sizeof(Long), Compare);
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld\n\n", ret);

	//9~10. DeleteFromFront
	index = DeleteFromFront(&array, sizeof(Long));
	if (index == -1)
	{
		printf("앞에서 지워졌습니다.\n");
	}

	index = DeleteFromFront(&array, sizeof(Long));
	if (index == -1)
	{
		printf("앞에서 지워졌습니다.\n\n");
	}

	//11~12. AppendFromRear
	object = 50;
	index = AppendFromRear(&array, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld, %ld\n", array.capacity, index + 1, ret);

	object = 60;
	index = AppendFromRear(&array, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld, %ld\n\n", array.capacity, index + 1, ret);

	//13. LinearSearchDuplicate
	object = 60;
	LinearSearchDuplicate(&array, &object, &indexes, &count, sizeof(Long), Compare);
	i = 0;
	while (i < count)
	{
		GetAt(&array, indexes[i], &ret, sizeof(Long));
		printf("%ld ", ret);
		i++;
	}

	if (indexes != NULL)
	{
		free(indexes);
		indexes = NULL;
	}
	printf("\n\n");

	//14~15. DeleteFromRear
	index = DeleteFromRear(&array, sizeof(Long));
	if (index == -1)
	{
		printf("뒤에서 삭제되었습니다.\n");
	}

	index = DeleteFromRear(&array, sizeof(Long));
	if (index == -1)
	{
		printf("뒤에서 삭제되었습니다.\n\n");
	}

	//16~17. AppendFromFront
	object = 80;
	index = AppendFromFront(&array, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n", index + 1, ret);

	object = 90;
	index = AppendFromFront(&array, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n\n", index + 1, ret);

	//18. LinearSearchUnique
	object = 80;
	index = LinearSearchUnique(&array, &object, sizeof(Long), Compare);
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n\n", index + 1, ret);

	//19. BubbleSort
	BubbleSort(&array, sizeof(Long), Compare);
	i = 0;
	while (i < array.length)
	{
		GetAt(&array, i, &ret, sizeof(Long));
		printf("%ld ", ret);
		i++;
	}
	printf("\n\n");

	//20~21. Delete
	index = Delete(&array, 1, sizeof(Long));
	if (index == -1)
	{
		printf("지워졌습니다.\n");
	}

	index = Delete(&array, 1, sizeof(Long));
	if (index == -1)
	{
		printf("지워졌습니다.\n\n");
	}

	//22. AppendFromFront
	object = 20;
	index = AppendFromFront(&array, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n\n", index + 1, ret);

	//23. AppendFromRear
	object = 10;
	index = AppendFromRear(&array, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n\n", index + 1, ret);

	//24~25. Modify
	object = 80;
	index = Modify(&array, 0, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n", index+1, ret);

	index = Modify(&array, 4, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n\n", index + 1, ret);

	//26.InsertSort
	InsertSort(&array, sizeof(Long), Compare);
	i = 0;
	while (i < array.length)
	{
		GetAt(&array, i, &ret, sizeof(Long));
		printf("%ld ", ret);
		i++;
	}
	printf("\n\n");

	//27. BinarySearchDuplicate
	object = 80;
	BinarySearchDuplicate(&array, &object, &indexes, &count, sizeof(Long), Compare);
	i = 0;
	while (i < count)
	{
		GetAt(&array, indexes[i], &ret, sizeof(Long));
		printf("%ld ", ret);
		i++;
	}
	
	if (indexes != NULL)
	{
		free(indexes);
		indexes = NULL;
	}
	printf("\n\n");

	//28. Clear
	Clear(&array);
	printf("할당량 : %ld, 사용량 : %ld\n\n", array.capacity, array.length);

	//29. Insert
	object = 10;
	index = Insert(&array, 0, &object, sizeof(Long));
	GetAt(&array, index, &ret, sizeof(Long));
	printf("%ld, %ld\n\n", index + 1, ret);

	//30. Merge
	//밑준비
	Create(&one, 3, sizeof(Long));
	object = 10;
	Store(&one, 0, &object, sizeof(Long));
	object = 30;
	Store(&one, 1, &object, sizeof(Long));
	object = 50;
	Store(&one, 2, &object, sizeof(Long));

	Create(&other, 4, sizeof(Long));
	object = 20;
	Store(&other, 0, &object, sizeof(Long));
	object = 40;
	Store(&other, 1, &object, sizeof(Long));
	object = 60;
	Store(&other, 2, &object, sizeof(Long));
	object = 80;
	Store(&other, 3, &object, sizeof(Long));

	Merge(&array, &one, &other, sizeof(Long), Compare);
	i = 0;
	while (i < array.length)
	{
		GetAt(&array, i, &ret, sizeof(Long));
		printf("%ld ", ret);
		i++;
	}
	printf("\n\n");

	//31. Destroy
	Destroy(&other);
	Destroy(&one);
	Destroy(&array);


	return 0;
}

int Compare(void* one, void* other) {
	Long* one_;
	Long* other_;
	int ret;

	one_ = (Long*)one;
	other_ = (Long*)other;

	if (*(one_) < *(other_)) {
		ret = -1;
	}
	else if (*(one_) == *(other_))
	{
		ret = 0;
	}
	else
	{
		ret = 1;
	}

	return ret;
}