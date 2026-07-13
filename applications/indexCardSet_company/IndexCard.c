#include "IndexCard.h"
#include <string.h>

#pragma warning(disable:4996)

/*
	명칭 : IndexCard_Create
	기능 : 색인카드를 만든다.
	출력 : 없음
	입력 : 상호, 할당량
*/
void IndexCard_Create(IndexCard* indexCard, char(*name), Long capacity) {
	strcpy(indexCard->name, name);
	Array_Create(&indexCard->businessCards, capacity, sizeof(BusinessCard*));
	indexCard->capacity = capacity;
	indexCard->length = 0;
}

/*
	명칭 : IndexCard_TakeIn
	기능 : 색인카드를 끼운다.
	출력 : 첨자
	입력 : 명함링크
*/
Long IndexCard_TakeIn(IndexCard* indexCard, BusinessCard* businessCardLink) {
	Long index;

	if (indexCard->length < indexCard->capacity)
	{
		index = Store(&indexCard->businessCards, indexCard->length, &businessCardLink, sizeof(BusinessCard*));
	}
	else
	{
		index = AppendFromRear(&indexCard->businessCards, &businessCardLink, sizeof(BusinessCard*));
		indexCard->capacity++;
	}
	indexCard->length++;

	return index;
}

/*
	명칭 : IndexCard_TakeOut
	기능 : 색인카드에서 꺼낸다.
	출력 : 첨자
	입력 : 첨자
*/
Long IndexCard_TakeOut(IndexCard* indexCard, Long index) {
	index = Array_Delete(&indexCard->businessCards, index, sizeof(BusinessCard*));
	indexCard->capacity--;
	indexCard->length--;

	return index;
}

/*
	명칭 : IndexCard_Find
	기능 : 색인카드에서 해당 명함링크의 위치를 찾는다.
	출력 : 첨자
	입력 : 명함링크
*/
Long IndexCard_Find(IndexCard* indexCard, BusinessCard* businessCardLink) {
	Long index;

	index = Array_LinearSearchUnique(&indexCard->businessCards, businessCardLink, sizeof(BusinessCard*), CompareBusinessCardLinks);

	return index;
}

/*
	명칭 : IndexCard_Arrange
	기능 : 색인카드를 정리한다.
	출력 : 없음
	입력 : 없음
*/
void IndexCard_Arrange(IndexCard* indexCard) {
	InsertSort(&indexCard->businessCards, sizeof(BusinessCard*), CompareBusinessCards);
}

/*
	명칭 : IndexCard_GetAt
	기능 : 색인카드에서 명함링크를 추출한다.
	출력 : 명함링크
	입력 : 첨자
*/
BusinessCard* IndexCard_GetAt(IndexCard* indexCard, Long index) {
	BusinessCard* businessCardLink;

	Array_GetAt(&indexCard->businessCards, index, &businessCardLink, sizeof(BusinessCard*));

	return businessCardLink;
}

/*
	명칭 : IndexCard_Destroy
	기능 : 색인카드를 지운다.
	출력 : 없음
	입력 : 상호, 할당량
*/
void IndexCard_Destroy(IndexCard* indexCard) {
	Array_Destroy(&indexCard->businessCards);
}

/*
	명칭 : CompareBusinessCardLinks
	기능 : 명함링크들을 비교한다..
	출력 : 반환값
	입력 : 하나, 다른
*/
int CompareBusinessCardLinks(void* one, void* other) {
	BusinessCard* one_ = *((BusinessCard**)one);
	BusinessCard* other_ = (BusinessCard*)other;
	int ret = 1;

	if (one_ == other_)
	{
		ret = 0;
	}

	return ret;
}

/*
	명칭 : CompareBusinessCards
	기능 : 명함링크들을 비교한다.
	출력 : 반환값
	입력 : 하나, 다른
*/
int CompareBusinessCards(void* one, void* other) {
	BusinessCard* one_ = *((BusinessCard**)one);
	BusinessCard* other_ = *((BusinessCard**)other);

	return strcmp(one_->personal.name, other_->personal.name);
}