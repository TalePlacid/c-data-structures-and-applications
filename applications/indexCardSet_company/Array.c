//Array.c
/*
*	명칭 : Array.c
*	기능 : 배열의 생성, 저장, 삽입, 전방추가, 후방추가, 삭제, 전방삭제, 후방삭제, 원위치, 수정, 단일 선형검색, 중복 선형검색, 단일 이진검색, 중복 이진검색, 선택정렬, 버블정렬, 삽입정렬, 병합, 추출, 제거
*	작성자 : 임재연
*	작성일 : 24-07-17
*/
#include "Array.h"
#include <stdio.h>
#include <stdlib.h>
#include <memory.h>

/*
	명칭 : Array_Create
	기능 : 배열을 힙에 할당한다.
	출력 : 없음
	입력 : 할당량
*/
void Array_Create(Array* array, Long capacity, size_t size) {
	array->front = calloc(capacity, size);
	array->capacity = capacity;
	array->length = 0;
}

/*
	명칭 : Array_Destroy
	기능 : 배열을 힙에서 할당해제한다.
	출력 : 없음
	입력 : 없음
*/
void Array_Destroy(Array* array) {
	if (array->front != NULL)
	{
		free(array->front);
	}
}

/*
	명칭 : Array_GetAt
	기능 : 배열요소를 추출한다.
	출력 : 객체
	입력 : 위치
*/
void Array_GetAt(Array* array, Long index, void* object, size_t size) {
	memcpy(object, ((char(*))array->front)+(index*size), size);
}

/*
	명칭 : Store
	기능 : 위치에 저장한다.
	출력 : 위치
	입력 : 위치, 객체
*/
Long Store(Array* array, Long index, void* object, size_t size) {
	memcpy(((char(*))array->front) + (index * size), object, size);
	array->length++;

	return index;
}

/*
	명칭 : Array_Insert
	기능 : 위치에 삽입한다.
	출력 : 위치
	입력 : 위치, 객체
*/
Long Array_Insert(Array* array, Long index, void* object, size_t size) {
	void(*objects) = NULL;
	Long i = 0;

	objects = calloc(array->capacity + 1, size);

	while (i < index)
	{
		memcpy(((char(*))objects) + (i * size), ((char(*))array->front) + (i * size), size);
		i++;
	}

	while (i < array->length)
	{
		memcpy(((char(*))objects) + ((i + 1)*size), ((char(*))array->front) + (i * size), size);
		i++;
	}

	if (array->front != NULL)
	{
		free(array->front);
	}

	array->front = objects;
	array->capacity++;
	memcpy(((char(*))array->front) + (index * size), object, size);
	array->length++;

	return index;
}

/*
	명칭 : SelectionSort
	기능 : 선택정렬한다.
	출력 : 없음
	입력 : 없음
*/
void SelectionSort(Array* array, size_t size, int (*compare)(void*, void*)) {
	void* object = NULL;
	Long minIndex;
	Long i = 0;
	Long j;

	object = malloc(size);

	while (i < array->length-1)
	{
		minIndex = i;
		j = i + 1;
		while (j < array->length)
		{
			if (compare(((char(*))array->front) + (j * size), ((char(*))array->front) + (minIndex * size)) < 0)
			{
				minIndex = j;
			}
			j++;
		}
		memcpy(object, ((char(*))array->front) + (i * size), size);
		memcpy(((char(*))array->front) + (i * size), ((char(*))array->front) + (minIndex * size), size);
		memcpy(((char(*))array->front) + (minIndex * size), object, size);
		i++;
	}

	if (object != NULL)
	{
		free(object);
	}
}

/*
	명칭 : BinarySearchUnique
	기능 : 단일 이진검색한다.
	출력 : 위치
	입력 : 키
*/
Long BinarySearchUnique(Array* array, void* key, size_t size, int (*compare)(void*, void*)) {
	Long front = 0;
	Long rear;
	Long middle;
	Long index = -1;

	rear = array->length - 1;
	middle = (front + rear) / 2;
	while (front <= rear && compare(((char(*))array->front) + (middle * size), key) != 0)
	{
		if (compare(((char(*))array->front) + (middle * size), key)<0)
		{
			front = middle + 1;
		}
		else
		{
			rear = middle - 1;
		}
		middle = (front + rear) / 2;
	}

	if (front <= rear)
	{
		index = middle;
	}

	return index;
}

/*
	명칭 : DeleteFromFront
	기능 : 전방삭제한다.
	출력 : 위치
	입력 : 없음
*/
Long DeleteFromFront(Array* array, size_t size) {
	void(*objects) = NULL;
	Long i = 1;
	Long index = -1;

	if (array->capacity > 1)
	{
		objects = calloc(array->capacity - 1, size);
	}

	while (i < array->length)
	{
		memcpy(((char(*))objects) + ((i - 1) * size), ((char(*))array->front) + (i * size), size);
		i++;
	}

	if (array->front != NULL)
	{
		free(array->front);
		array->front = NULL;
	}

	if (array->capacity > 1)
	{
		array->front = objects;
	}

	array->length--;
	array->capacity--;

	return index;
}

/*
	명칭 : AppendFromRear
	기능 : 후방추가한다.
	출력 : 위치
	입력 : 객체
*/
Long AppendFromRear(Array* array, void* object, size_t size) {
	void(*objects) = NULL;
	Long i = 0;
	Long index;

	objects = calloc(array->capacity + 1, size);

	while (i < array->length)
	{
		memcpy(((char(*))objects) + (i * size), ((char(*))array->front) + (i * size), size);
		i++;
	}

	if (array->front != NULL)
	{
		free(array->front);
	}

	array->front = objects;
	array->capacity++;
	index = array->capacity - 1;
	memcpy(((char(*))array->front) + (index * size), object, size);
	array->length++;

	return index;
}

/*
	명칭 : Array_LinearSearchDuplicate
	기능 : 중복 선형검색한다.
	출력 : 위치들, 개수
	입력 : 키
*/
void Array_LinearSearchDuplicate(Array* array, void* key, Long* (*indexes), Long* count, size_t size, int (*compare)(void*, void*)) {
	Long i = 0;
	Long j = 0;

	(*count) = 0;
	(*indexes) = (Long(*))calloc(array->length, sizeof(Long));

	while (i < array->length)
	{
		if (compare(((char(*))array->front) + ( i * size), key) == 0)
		{
			(*indexes)[j] = i;
			j++;
			(*count)++;
		}
		i++;
	}
}

/*
	명칭 : DeleteFromRear
	기능 : 후방삭제한다.
	출력 : 위치
	입력 : 없음
*/
Long DeleteFromRear(Array* array, size_t size) {
	void(*objects) = NULL;
	Long i = 0;
	Long index = -1;

	if (array->capacity > 1)
	{
		objects = calloc(array->capacity - 1, size);
	}

	while (i < array->capacity-1)
	{
		memcpy(((char(*))objects) + (i * size), ((char(*))array->front) + (i * size), size);
		i++;
	}

	if (array->front != NULL)
	{
		free(array->front);
		array->front = NULL;
	}

	if (array->capacity > 1)
	{
		array->front = objects;
	}

	array->length--;
	array->capacity--;

	return index;
}

/*
	명칭 : AppendFromFront
	기능 : 전방추가한다.
	출력 : 위치
	입력 : 위치, 객체
*/
Long AppendFromFront(Array* array, void* object, size_t size) {
	void(*objects) = NULL;
	Long i = 0;
	Long index = 0;

	objects = calloc(array->capacity + 1, size);
	while (i < array->length)
	{
		memcpy(((char(*))objects) + ((i + 1) * size), ((char(*))array->front) + (i * size), size);
		i++;
	}

	if (array->front != NULL)
	{
		free(array->front);
	}

	array->front = objects;
	array->capacity++;
	memcpy(((char(*))array->front) + (index * size), object, size);
	array->length++;
	
	return index;
}

/*
	명칭 : Array_LinearSearchUnique
	기능 : 단일 선형검색한다.
	출력 : 위치
	입력 : 키
*/
Long Array_LinearSearchUnique(Array* array, void* key, size_t size, int (*compare)(void*, void*)) {
	Long i = 0;
	Long index = -1;

	while (i < array->length && compare(((char(*))array->front) + (i * size), key) != 0)
	{
		i++;
	}

	if (i < array->length)
	{
		index = i;
	}
	return index;
}

/*
	명칭 : BubbleSort
	기능 : 버블정렬한다.
	출력 : 없음
	입력 : 없음
*/
void BubbleSort(Array* array, size_t size, int (*compare)(void*, void*)) {
	void* object = NULL;
	Long i = 0;
	Long j;
	Long flag = 0;

	object = malloc(size);

	while (i < array->length - 1 && flag == 0)
	{
		j = 0;
		flag = 1;
		while (j < array->length-i-1)
		{
			if (compare(((char(*))array->front) + (j * size), ((char(*))array->front) + ((j + 1) * size)) > 0)
			{
				memcpy(object, ((char(*))array->front) + (j * size), size);
				memcpy(((char(*))array->front) + (j * size), ((char(*))array->front) + ((j + 1) * size), size);
				memcpy(((char(*))array->front) + ((j + 1) * size), object, size);
				flag = 0;
			}
			j++;
		}
		i++;
	}
}

/*
	명칭 : Array_Delete
	기능 : 위치번째를 삭제한다.
	출력 : 위치
	입력 : 위치
*/
Long Array_Delete(Array* array, Long index, size_t size) {
	void(*objects) = NULL;
	Long i = 0;

	if (array->capacity > 1)
	{
		objects = calloc(array->capacity - 1, size);
	}

	while (i < index)
	{
		memcpy(((char(*))objects) + (i * size), ((char(*))array->front) + (i * size), size);
		i++;
	}

	i = index + 1;
	while (i < array->length)
	{
		memcpy(((char(*))objects) + ((i - 1) * size), ((char(*))array->front) + (i * size), size);
		i++;
	}

	if (array->front != NULL)
	{
		free(array->front);
		array->front = NULL;
	}

	if (array->capacity > 1)
	{
		array->front = objects;
	}

	array->length--;
	array->capacity--;
	index = -1;

	return index;
}

/*
	명칭 : Modify
	기능 : 위치번째를 수정한다.
	출력 : 위치
	입력 : 위치, 객체
*/
Long Modify(Array* array, Long index, void* object, size_t size) {
	memcpy(((char(*))array->front) + (index * size), object, size);

	return index;
}

/*
	명칭 : InsertSort
	기능 : 삽입정렬한다.
	출력 : 없음
	입력 : 없음
*/
void InsertSort(Array* array, size_t size, int (*compare)(void*, void*)) {
	void* key = NULL;
	Long i = 1;
	Long j;

	key = malloc(size);

	while (i < array->length)
	{
		memcpy(key, ((char(*))array->front) + (i * size), size);
		j = i - 1;
		while (j >= 0 && compare(((char(*))array->front) + (j * size), key) > 0)
		{
			memcpy(((char(*))array->front) + ((j + 1) * size), ((char(*))array->front) + (j * size), size);
			j--;
		}
		memcpy(((char(*))array->front) + ((j + 1) * size), key, size);
		i++;
	}

	if (key != NULL)
	{
		free(key);
	}
}

/*
	명칭 : BinarySearchDuplicate
	기능 : 중복 이진검색한다.
	출력 : 위치들, 개수
	입력 : 키
*/
void BinarySearchDuplicate(Array* array, void* key, Long* (*indexes), Long* count, size_t size, int (*compare)(void*, void*)) {
	Long front = 0;
	Long rear;
	Long middle;
	Long i = 0;
	Long j;

	(*count) = 0;
	(*indexes) = (Long(*))calloc(array->length, sizeof(Long));

	rear = array->length - 1;
	middle = (front + rear) / 2;

	while (front <= rear && compare(((char(*))array->front) + (middle * size), key)!=0)
	{
		if (compare(((char(*))array->front) + (middle * size), key) < 0)
		{
			front = middle + 1;
		}
		else
		{
			rear = middle - 1;
		}
		middle = (front + rear) / 2;
	}

	j = middle - 1;
	while (j >= 0 && compare(((char(*))array->front) + (j * size), key) >= 0)
	{
		j--;
	}

	j++;

	while (j < array->length && compare(((char(*))array->front) + (j * size), key) <= 0)
	{
		(*indexes)[i] = j;
		i++;
		(*count)++;
		j++;
	}
}

/*
	명칭 : Clear
	기능 : 원위치한다.
	출력 : 없음
	입력 : 없음
*/
void Clear(Array* array) {
	if (array->front != NULL)
	{
		free(array->front);
		array->front = NULL;
	}

	array->length = 0;
	array->capacity = 0;
}

/*
	명칭 : Merge
	기능 : 병합한다.
	출력 : 없음
	입력 : 한 배열, 다른 배열
*/
void Merge(Array* array, Array* one, Array* other, size_t size, int (*compare)(void*, void*)) {
	Long i = 0;
	Long j = 0;
	Long k = 0;

	Long mergeLength;

	mergeLength = one->length + other->length;

	if (array->front != NULL)
	{
		free(array->front);
		array->front = NULL;
	}

	array->front = calloc(mergeLength, size);

	while (i < one->length && j < other->length)
	{
		if (compare(((char(*))one->front) + (i * size), ((char(*))other->front) + (j * size)) < 0)
		{
			memcpy(((char(*))array->front) + (k * size), ((char(*))one->front) + (i * size), size);
			i++;
		}
		else
		{
			memcpy(((char(*))array->front) + (k * size), ((char(*))other->front) + (j * size), size);
			j++;
		}
		k++;
	}

	while (i < one->length)
	{
		memcpy(((char(*))array->front) + (k * size), ((char(*))one->front) + (i * size), size);
		k++;
		i++;
	}

	while (j < other->length)
	{
		memcpy(((char(*))array->front) + (k * size), ((char(*))other->front) + (j * size), size);
		k++;
		j++;
	}

	array->capacity = mergeLength;
	array->length = mergeLength;
}