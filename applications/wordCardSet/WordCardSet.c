#include "WordCardSet.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma warning(disable:4996)

int main(int argc, char* argv[]) {
	WordCardSet wordCardSet;
	WordCard* index;
	WordCard wordCard1 = { {"geez", "감탄사", "아이고", "geez!"} };
	WordCard wordCard2 = { {"ouch", "감탄사", "아이고", "ouch!"} };
	WordCard wordCard3 = { {"best", "형용사", "최고의", "best seller"} };
	WordCard wordCard4 = { {"art", "명사", "기술", "The art of war"} };
	WordCard wordCard5 = { {"art", "명사", "예술", "art school"} };
	WordCard* (*indexes);
	Long count;
	Long i = 0;
	WordCard wordCard;
	WordCard* previous = NULL;

	//0. Create
	WordCardSet_Create(&wordCardSet);

	//1. Load
	count = Load(&wordCardSet);
	if (count > 0)
	{
		index = WordCardSet_First(&wordCardSet);
		while (index != previous)
		{
			printf("%s, %s, %s, %s\n", index->word.spelling, index->word.wordClass, index->word.meaning, index->word.example);
			previous = index;
			index = WordCardSet_Next(&wordCardSet);
		}
		printf("\n");
	}
	printf("%ld개 적재되었습니다.\n\n", count);

	//2~6. TakeIn
	index = TakeIn(&wordCardSet, wordCard1);
	printf("%s, %s, %s, %s\n", index->word.spelling, index->word.wordClass, index->word.meaning, index->word.example);

	index = TakeIn(&wordCardSet, wordCard2);
	printf("%s, %s, %s, %s\n", index->word.spelling, index->word.wordClass, index->word.meaning, index->word.example);

	index = TakeIn(&wordCardSet, wordCard3);
	printf("%s, %s, %s, %s\n", index->word.spelling, index->word.wordClass, index->word.meaning, index->word.example);

	index = TakeIn(&wordCardSet, wordCard4);
	printf("%s, %s, %s, %s\n", index->word.spelling, index->word.wordClass, index->word.meaning, index->word.example);

	index = TakeIn(&wordCardSet, wordCard5);
	printf("%s, %s, %s, %s\n\n", index->word.spelling, index->word.wordClass, index->word.meaning, index->word.example);

	//7. FindBySpelling
	FindBySpelling(&wordCardSet, "art", &indexes, &count);

	while (i < count)
	{
		printf("%s, %s, %s, %s\n", indexes[i]->word.spelling, indexes[i]->word.wordClass, indexes[i]->word.meaning, indexes[i]->word.example);
		i++;
	}
	printf("\n");

	//8. Move to indexes[0]
	index = WordCardSet_Move(&wordCardSet, indexes[0]);
	printf("%s, %s, %s, %s\n\n", index->word.spelling, index->word.wordClass, index->word.meaning, index->word.example);

	if (indexes != NULL)
	{
		free(indexes);
		indexes = NULL;
	}

	//9. FindByMeaning
	FindByMeaning(&wordCardSet, "아이고", &indexes, &count);
	i = 0;
	while (i < count)
	{
		printf("%s, %s, %s, %s\n", indexes[i]->word.spelling, indexes[i]->word.wordClass, indexes[i]->word.meaning, indexes[i]->word.example);
		i++;
	}
	printf("\n");

	//10. TakeOut indexes[1]
	wordCard = TakeOut(&wordCardSet, indexes[1]);
	printf("%s, %s, %s, %s\n\n", wordCard.word.spelling, wordCard.word.wordClass, wordCard.word.meaning, wordCard.word.example);

	if (indexes != NULL)
	{
		free(indexes);
	}

	//11. First
	index = WordCardSet_First(&wordCardSet);
	printf("%s, %s, %s, %s\n\n", index->word.spelling, index->word.wordClass, index->word.meaning, index->word.example);

	//12. Next
	index = WordCardSet_Next(&wordCardSet);
	printf("%s, %s, %s, %s\n\n", index->word.spelling, index->word.wordClass, index->word.meaning, index->word.example);

	//13. Previous
	index = WordCardSet_Previous(&wordCardSet);
	printf("%s, %s, %s, %s\n\n", index->word.spelling, index->word.wordClass, index->word.meaning, index->word.example);

	//14. Last
	index = WordCardSet_Last(&wordCardSet);
	printf("%s, %s, %s, %s\n\n", index->word.spelling, index->word.wordClass, index->word.meaning, index->word.example);

	//15. Save
	count = Save(&wordCardSet);
	printf("%ld개 저장되었습니다.\n\n", count);

	//16. Destroy
	WordCardSet_Destroy(&wordCardSet);

	return 0;
}

/*
*	명칭 : WordCardSet_Create
*	기능 : 단어카드집을 만든다.
*	출력 : 없음
*	입력 : 없음
*/
void WordCardSet_Create(WordCardSet* wordCardSet) {
	Create(&wordCardSet->wordCards);
	wordCardSet->length = 0;
	wordCardSet->current = NULL;
}

/*
*	명칭 : Load
*	기능 : 적재한다.
*	출력 : 개수
*	입력 : 없음
*/
Long Load(WordCardSet* wordCardSet) {
	FILE* file;
	size_t flag;
	Node* node;
	WordCard wordCard;

	file = fopen("Words.dat", "rb");
	if (file != NULL)
	{
		flag = fread(&wordCard, sizeof(WordCard), 1, file);
		while (!feof(file) && flag != 0)
		{
			node = AppendFromTail(&wordCardSet->wordCards, &wordCard, sizeof(WordCard));
			wordCardSet->length++;
			wordCardSet->current = (WordCard*)(node + 1);
			flag = fread(&wordCard, sizeof(WordCard), 1, file);
		}

		fclose(file);
	}

	return wordCardSet->length;
}

/*
*	명칭 : TakeIn
*	기능 : 단어카드를 끼운다.
*	출력 : 위치
*	입력 : 단어카드
*/
WordCard* TakeIn(WordCardSet* wordCardSet, WordCard wordCard) {
	Node* node;

	node = AppendFromTail(&wordCardSet->wordCards, &wordCard, sizeof(WordCard));
	wordCardSet->length++;
	wordCardSet->current = (WordCard*)(node + 1);

	return wordCardSet->current;
}

/*
*	명칭 : FindBySpelling
*	기능 : 철자로 찾는다.
*	출력 : 위치들, 개수
*	입력 : 철자
*/
void FindBySpelling(WordCardSet* wordCardSet, char(*spelling), WordCard** (*indexes), Long* count) {
	Node* (*nodes);
	Long i = 0;

	LinearSearchDuplicate(&wordCardSet->wordCards, spelling, &nodes, count, CompareSpellings);

	(*indexes) = (WordCard * (*))calloc(wordCardSet->length, sizeof(WordCard*));

	while (i < *count)
	{
		(*indexes)[i] = (WordCard*)(nodes[i] + 1);
		i++;
	}

	if (nodes != NULL)
	{
		free(nodes);
	}
}

/*
*	명칭 : FindByMeaning
*	기능 : 뜻으로 찾는다.
*	출력 : 위치들, 개수
*	입력 : 뜻
*/
void FindByMeaning(WordCardSet* wordCardSet, char(*meaning), WordCard** (*indexes), Long* count) {
	Node* (*nodes);
	Long i = 0;

	LinearSearchDuplicate(&wordCardSet->wordCards, meaning, &nodes, count, CompareMeanings);

	(*indexes) = (WordCard * (*))calloc(wordCardSet->length, sizeof(WordCard*));

	while (i < *count)
	{
		(*indexes)[i] = (WordCard*)(nodes[i] + 1);
		i++;
	}

	if (nodes != NULL)
	{
		free(nodes);
	}
}

/*
*	명칭 : TakeOut
*	기능 : 단어카드를 꺼낸다.
*	출력 : 단어카드
*	입력 : 위치
*/
WordCard TakeOut(WordCardSet* wordCardSet, WordCard* index) {
	Node* node;
	WordCard wordCard;
	Node* previous;
	Node* next;

	node = LinearSearchUnique(&wordCardSet->wordCards, index, CompareIndexes);
	GetAt(&wordCardSet->wordCards, node, &wordCard, sizeof(WordCard));

	previous = node->previous;
	next = node->next;

	Delete(&wordCardSet->wordCards, node);
	wordCardSet->length--;
	if (next != node)
	{
		wordCardSet->current = (WordCard*)(next + 1);
	}
	else if (previous != node)
	{
		wordCardSet->current = (WordCard*)(previous + 1);
	}
	else
	{
		wordCardSet->current = NULL;
	}

	return wordCard;
}

/*
*	명칭 : WordCardSet_First
*	기능 : 처음으로 이동한다.
*	출력 : 위치
*	입력 : 없음
*/
WordCard* WordCardSet_First(WordCardSet* wordCardSet) {
	Node* node;

	node = First(&wordCardSet->wordCards);
	wordCardSet->current = (WordCard*)(node + 1);

	return wordCardSet->current;
}

/*
*	명칭 : WordCardSet_Previous
*	기능 : 이전으로 이동한다.
*	출력 : 위치
*	입력 : 없음
*/
WordCard* WordCardSet_Previous(WordCardSet* wordCardSet) {
	Node* node;

	node = Previous(&wordCardSet->wordCards);
	wordCardSet->current = (WordCard*)(node + 1);

	return wordCardSet->current;
}

/*
*	명칭 : WordCardSet_Next
*	기능 : 다음으로 이동한다.
*	출력 : 위치
*	입력 : 없음
*/
WordCard* WordCardSet_Next(WordCardSet* wordCardSet) {
	Node* node;

	node = Next(&wordCardSet->wordCards);
	wordCardSet->current = (WordCard*)(node + 1);

	return wordCardSet->current;
}

/*
*	명칭 : WordCardSet_Last
*	기능 : 마지막으로 이동한다.
*	출력 : 위치
*	입력 : 없음
*/
WordCard* WordCardSet_Last(WordCardSet* wordCardSet) {
	Node* node;

	node = Last(&wordCardSet->wordCards);
	wordCardSet->current = (WordCard*)(node + 1);

	return wordCardSet->current;
}

/*
*	명칭 : WordCardSet_Move
*	기능 : 마지막으로 이동한다.
*	출력 : 위치
*	입력 : 위치
*/
WordCard* WordCardSet_Move(WordCardSet* wordCardSet, WordCard* index) {
	Node* node;

	node = LinearSearchUnique(&wordCardSet->wordCards, index, CompareIndexes);
	node = Move(&wordCardSet->wordCards, node);
	wordCardSet->current = (WordCard*)(node + 1);

	return wordCardSet->current;
}

/*
*	명칭 : Save
*	기능 : 저장한다.
*	출력 : 개수
*	입력 : 없음
*/
Long Save(WordCardSet* wordCardSet) {
	FILE* file;
	Node* previous = NULL;
	Node* node;
	WordCard wordCard;

	file = fopen("Words.dat", "wb");
	if (file != NULL)
	{
		node = First(&wordCardSet->wordCards);
		while (node != previous)
		{
			GetAt(&wordCardSet->wordCards, node, &wordCard, sizeof(WordCard));
			fwrite(&wordCard, sizeof(WordCard), 1, file);
			previous = node;
			node = Next(&wordCardSet->wordCards);
		}

		fclose(file);
	}

	return wordCardSet->length;
}

/*
*	명칭 : WordCardSet_Destroy
*	기능 : 단어카드집을 지운다.
*	출력 : 없음
*	입력 : 없음
*/
void WordCardSet_Destroy(WordCardSet* wordCardSet) {
	Destroy(&wordCardSet->wordCards);
}

/*
*	명칭 : CompareSpellings
*	기능 : 철자로 비교한다.
*	출력 : 비교값
*	입력 : 하나, 다른
*/
int CompareSpellings(void* one, void* other) {
	WordCard* one_ = (WordCard*)one;
	char(*other_) = (char(*))other;

	return strcmp(one_->word.spelling, other_);
}

/*
*	명칭 : CompareSpellings
*	기능 : 철자로 비교한다.
*	출력 : 비교값
*	입력 : 하나, 다른
*/
int CompareMeanings(void* one, void* other) {
	WordCard* one_ = (WordCard*)one;
	char(*other_) = (char(*))other;

	return strcmp(one_->word.meaning, other_);
}

/*
*	명칭 : CompareIndexes
*	기능 : 주소로 비교한다.
*	출력 : 비교값
*	입력 : 하나, 다른
*/
int CompareIndexes(void* one, void* other) {
	int ret;

	if (one == other)
	{
		ret = 0;
	}
	else
	{
		ret = 1;
	}

	return ret;
}