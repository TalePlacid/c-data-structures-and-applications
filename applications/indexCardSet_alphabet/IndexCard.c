#include "IndexCard.h"
#include "WordCardSet.h"

#include <string.h>

#pragma warning(disable:4996)

/*
*	명칭 : IndexCard_Create
*	기능 : 색인카드를 만든다.
*	출력 : 없음
*	입력 : 알파벳, 할당량
*/
void IndexCard_Create(IndexCard* indexCard, char alphabet, Long capacity) {
	indexCard->index.alphabet = alphabet;
	if (indexCard->index.alphabet < 'a')
	{
		indexCard->index.alphabet = (char)(((Long)indexCard->index.alphabet) + 32);
	}

	Array_Create(&indexCard->wordCards, capacity, sizeof(WordCard*));

	indexCard->capacity = capacity;
	indexCard->length = 0;
}

/*
*	명칭 : IndexCard_TakeIn
*	기능 : 색인카드에 끼운다.
*	출력 : 첨자
*	입력 : 단어카드링크
*/
Long IndexCard_TakeIn(IndexCard* indexCard, WordCard* wordCardLink) {
	Long index;

	if (indexCard->length <indexCard->capacity)
	{
		index = Store(&indexCard->wordCards, indexCard->length, &wordCardLink, sizeof(WordCard*));
	}
	else
	{
		index = AppendFromRear(&indexCard->wordCards, &wordCardLink, sizeof(WordCard*));
		(indexCard->capacity)++;
	}
	(indexCard->length)++;

	return index;
}

/*
*	명칭 : IndexCard_TakeOut
*	기능 : 색인카드에서 꺼낸다.
*	출력 : 첨자
*	입력 : 첨자
*/
Long IndexCard_TakeOut(IndexCard* indexCard, Long index) {
	index = Array_Delete(&indexCard->wordCards, index, sizeof(WordCard*));
	(indexCard->capacity)--;
	(indexCard->length)--;

	return index;
}

/*
*	명칭 : IndexCard_Find
*	기능 : 색인카드에서 찾는다.
*	출력 : 첨자
*	입력 : 단어카드링크
*/
Long IndexCard_Find(IndexCard* indexCard, WordCard* wordCardLink) {
	Long index;

	index = Array_LinearSearchUnique(&indexCard->wordCards, wordCardLink, sizeof(WordCard*), CompareWordCardLinks);

	return index;
}

/*
*	명칭 : IndexCard_Arrange
*	기능 : 색인카드를 정리한다.
*	출력 : 없음
*	입력 : 없음
*/
void IndexCard_Arrange(IndexCard* indexCard) {
	InsertSort(&indexCard->wordCards, sizeof(WordCard*), CompareWordCards);
}

/*
*	명칭 : IndexCard_GetAt
*	기능 : 색인카드에서 단어카드 링크를 추출한다.
*	출력 : 단어카드 링크
*	입력 : 첨자
*/
WordCard* IndexCard_GetAt(IndexCard* indexCard, Long index) {
	WordCard* wordCardLink;

	Array_GetAt(&indexCard->wordCards, index, &wordCardLink, sizeof(WordCard*));

	return wordCardLink;
}

/*
*	명칭 : IndexCard_Destroy
*	기능 : 색인카드를 지운다.
*	출력 : 없음
*	입력 : 없음
*/
void IndexCard_Destroy(IndexCard* indexCard) {
	Array_Destroy(&indexCard->wordCards);
}

/*
*	명칭 : CompareWordCardLinks
*	기능 : 단어카드 링크들끼리 비교한다.
*	출력 : 비교값
*	입력 : 하나, 다른
*/
int CompareWordCardLinks(void* one, void* other) {
	WordCard* one_ = *(WordCard**)one;
	int ret = 1;

	if (one_ == other)
	{
		ret = 0;
	}
	
	return ret;
}

/*
*	명칭 : CompareWordCards
*	기능 : 단어카드들끼리 비교한다.
*	출력 : 비교값
*	입력 : 하나, 다른
*/
int CompareWordCards(void* one, void* other) {
	WordCard* one_ = *(WordCard**)one;
	WordCard* other_ = *(WordCard**)other;

	return strcmpi(one_->word.spelling, other_->word.spelling);
}