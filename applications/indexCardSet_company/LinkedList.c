#include "LinkedList.h"

#include <stdlib.h>
#include <memory.h>

/*
	명칭 : Create
	기능 : 연결리스트를 만든다.
	출력 : 없음.
	입력 : 없음.
*/
void Create(LinkedList* linkedList){
	linkedList->head = NULL;
	linkedList->tail = NULL;
	linkedList->length = 0;
	linkedList->current = NULL;
}

/*
	명칭 : Destroy
	기능 : 연결리스트를 지운다.
	출력 : 없음.
	입력 : 없음.
*/
void Destroy(LinkedList* linkedList) {
	Node* next;
	Node* it;

	it = linkedList->head;
	while (it != NULL)
	{
		next = it->next;
		if (next == it)
		{
			next = NULL;
		}

		free(it);
		it = next;
	}

	linkedList->head = NULL;
	linkedList->tail = NULL;
	linkedList->length = 0;
	linkedList->current = NULL;
}

/*
	명칭 : GetAt
	기능 : 위치에서 객체를 얻는다.
	출력 : 객체
	입력 : 위치
*/
void GetAt(LinkedList* linkedList, Node* index, void* object, size_t size) {
	memcpy(object, index + 1, size);
}

/*
	명칭 : AppendFromHead
	기능 : 머리에서 삽입한다.
	출력 : 위치.
	입력 : 객체.
*/
Node* AppendFromHead(LinkedList* linkedList, void* object, size_t size) {
	linkedList->current = (Node*)malloc(sizeof(Node) + size);
	memcpy(linkedList->current + 1, object, size);

	linkedList->current->previous = linkedList->current;
	if (linkedList->head != NULL)
	{
		linkedList->current->next = linkedList->head;
		linkedList->head->previous = linkedList->current;
	}
	else
	{
		linkedList->current->next = linkedList->current;
		linkedList->tail = linkedList->current;
	}
	linkedList->head = linkedList->current;

	linkedList->length++;

	return linkedList->current;
}

/*
	명칭 : InsertBefore
	기능 : 이전 위치에서 삽입한다.
	출력 : 위치
	입력 : 위치, 객체
*/
Node* InsertBefore(LinkedList* linkedList, Node* index, void* object, size_t size) {
	linkedList->current = (Node*)malloc(sizeof(Node) + size);
	memcpy(linkedList->current + 1, object, size);

	linkedList->current->next = index;
	if (linkedList->head != index)
	{
		linkedList->current->previous = index->previous;
		index->previous->next = linkedList->current;
	}
	else
	{
		linkedList->current->previous = linkedList->current;
		linkedList->head = linkedList->current;
	}
	index->previous = linkedList->current;

	linkedList->length++;

	return linkedList->current;
}

/*
	명칭 : InsertAfter
	기능 : 이후 위치에서 삽입한다.
	출력 : 위치
	입력 : 위치, 객체
*/
Node* InsertAfter(LinkedList* linkedList, Node* index, void* object, size_t size) {
	linkedList->current = (Node*)malloc(sizeof(Node) + size);
	memcpy(linkedList->current + 1, object, size);

	linkedList->current->previous = index;
	if (linkedList->tail != index)
	{
		linkedList->current->next = index->next;
		index->next->previous = linkedList->current;
	}
	else
	{
		linkedList->current->next = linkedList->current;
		linkedList->tail = linkedList->current;
	}

	index->next = linkedList->current;
	linkedList->length++;

	return linkedList->current;
}

/*
	명칭 : AppendFromTail
	기능 : 꼬리에서 추가한다.
	출력 : 위치
	입력 : 객체
*/
Node* AppendFromTail(LinkedList* linkedList, void* object, size_t size) {
	linkedList->current = (Node*)malloc(sizeof(Node) + size);
	memcpy(linkedList->current + 1, object, size);

	linkedList->current->next = linkedList->current;
	if (linkedList->tail != NULL)
	{
		linkedList->current->previous = linkedList->tail;
		linkedList->tail->next = linkedList->current;
	}
	else
	{
		linkedList->current->previous = linkedList->current;
		linkedList->head = linkedList->current;
	}
	linkedList->tail = linkedList->current;

	linkedList->length++;

	return linkedList->current;
}

/*
	명칭 : LinearSearchUnique
	기능 : 선형검색(유일)한다.
	출력 : 위치
	입력 : 키
*/
Node* LinearSearchUnique(LinkedList* linkedList, void* key, int (*compare)(void*, void*)) {
	Node* index = NULL;
	Node* previous = NULL;
	Node* it;

	it = linkedList->head;
	while (it != previous && compare(it+1, key) != 0)
	{
		previous = it;
		it = it->next;
	}

	if (it != previous)
	{
		index = it;
	}

	return index;
}

/*
	명칭 : LinearSearchDuplicate
	기능 : 선형검색(중복허용)한다.
	출력 : 위치들, 개수
	입력 : 키
*/
void LinearSearchDuplicate(LinkedList* linkedList, void* key, Node** (*indexes), Long* count, int (*compare)(void*, void*)) {
	Node* previous = NULL;
	Node* it;
	Long i = 0;

	(*count) = 0;
	(*indexes) = (Node * (*))calloc(linkedList->length, sizeof(Node*));

	it = linkedList->head;
	while (it != previous)
	{
		if (compare(it+1, key) == 0)
		{
			(*indexes)[i] = it;
			i++;
			(*count)++;
		}
		previous = it;
		it = it->next;
	}
}

/*
	명칭 : Delete
	기능 : 위치의 노드를 삭제한다.
	출력 : 위치
	입력 : 위치
*/
Node* Delete(LinkedList* linkedList, Node* index) {
	Node* previous;
	Node* next;

	previous = index->previous;
	next = index->next;

	if (previous != index && next != index)
	{
		previous->next = next;
		next->previous = previous;
		linkedList->current = next;
	}
	else if (previous == index && next != index)
	{
		next->previous = next;
		linkedList->head = next;
		linkedList->current = next;
	}
	else if (previous != index && next == index)
	{
		previous->next = previous;
		linkedList->tail = previous;
		linkedList->current = previous;
	}
	else
	{
		linkedList->head = NULL;
		linkedList->tail = NULL;
		linkedList->current = NULL;
	}

	if (index != NULL)
	{
		free(index);
		index = NULL;
	}

	linkedList->length--;

	return index;
}

/*
	명칭 : DeleteFromHead
	기능 : 머리에서 삭제한다.
	출력 : 위치
	입력 : 위치
*/
Node* DeleteFromHead(LinkedList* linkedList) {
	Node* index;

	index = linkedList->head;
	if (linkedList->tail != index)
	{
		index->next->previous = index->next;
		linkedList->head = index->next;
		linkedList->current = index->next;
	}
	else
	{
		linkedList->head = NULL;
		linkedList->tail = NULL;
		linkedList->current = NULL;
	}

	if (index != NULL)
	{
		free(index);
		index = NULL;
	}

	linkedList->length--;

	return index;
}

/*
	명칭 : DeleteFromTail
	기능 : 꼬리에서 삭제한다.
	출력 : 위치
	입력 : 위치
*/
Node* DeleteFromTail(LinkedList* linkedList) {
	Node* index;

	index = linkedList->tail;
	if (linkedList->head != index)
	{
		index->previous->next = index->previous;
		linkedList->tail = index->previous;
		linkedList->current = index->previous;
	}
	else
	{
		linkedList->head = NULL;
		linkedList->tail = NULL;
		linkedList->current = NULL;
	}

	if (index != NULL)
	{
		free(index);
		index = NULL;
	}

	linkedList->length--;

	return index;
}

/*
	명칭 : DeleteAllItems
	기능 : 모든 항목들을 삭제한다.
	출력 : 없음
	입력 : 없음
*/
void DeleteAllItems(LinkedList* linkedList) {
	Node* previous = NULL;
	Node* it;

	it = linkedList->head;
	while (it != previous)
	{
		previous = it;
		linkedList->head = it->next;

		if (it != NULL)
		{
			free(it);
		}
		it = linkedList->head;
	}

	linkedList->head = NULL;
	linkedList->tail = NULL;
	linkedList->length = 0;
	linkedList->current = NULL;
}
/*
	명칭 : Move
	기능 : 위치로 이동한다.
	출력 : 위치
	입력 : 위치
*/
Node* Move(LinkedList* linkedList, Node* index) {
	linkedList->current = index;

	return linkedList->current;
}

/*
	명칭 : First
	기능 : 첫번째 위치로 이동한다.
	출력 : 위치
	입력 : 없음
*/
Node* First(LinkedList* linkedList) {
	linkedList->current = linkedList->head;

	return linkedList->current;
}

/*
	명칭 : Next
	기능 : 다음 위치로 이동한다.
	출력 : 위치
	입력 : 없음
*/
Node* Next(LinkedList* linkedList) {
	linkedList->current = linkedList->current->next;

	return linkedList->current;
}

/*
	명칭 : Previous
	기능 : 이전 위치로 이동한다.
	출력 : 위치
	입력 : 없음
*/
Node* Previous(LinkedList* linkedList) {
	linkedList->current = linkedList->current->previous;

	return linkedList->current;
}

/*
	명칭 : Last
	기능 : 마지막 위치로 이동한다.
	출력 : 위치
	입력 : 없음
*/
Node* Last(LinkedList* linkedList) {
	linkedList->current = linkedList->tail;

	return linkedList->current;
}