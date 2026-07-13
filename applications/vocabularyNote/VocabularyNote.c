/*
*	명칭 : VocabularyNote.c
*	기능 : 단어장 만들기, 기재하기, 단어 추출하기, 철자로 찾기, 뜻으로 찾기, 고치기, 지우기, 정리하기, 단어장 지우기.
*	작성자 : 임재연
*	작성일 : 24-07-22
*/
#include "VocabularyNote.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#pragma warning(disable:4996)

#if 0
int main(int argc, char* argv[]) {
	VocabularyNote vocabularyNote;
	Long index;
	Word ret;
	Long(*indexes);
	Long count;
	Long i = 0;


	//0. 단어장 만들기
	VocabularyNote_Create(&vocabularyNote, 3);
	printf("할당량 : %ld, 사용량 : %ld\n\n", vocabularyNote.capacity, vocabularyNote.length);

	//1. 적재하기
	count = Load(&vocabularyNote);
	while (i < count)
	{
		ret = VocabularyNote_GetAt(&vocabularyNote, i);
		printf("%ld, %s, %s, %s, %s\n", i + 1, ret.spelling, ret.wordClass, ret.meaning, ret.example);
		i++;
	}
	printf("\n");

	//2~5. 기재하기
	index = Record(&vocabularyNote, "king", "명사", "왕", "I am the king of the world!");
	ret = VocabularyNote_GetAt(&vocabularyNote, index);
	printf("%ld, %s, %s, %s, %s\n", index + 1, ret.spelling, ret.wordClass, ret.meaning, ret.example);

	index = Record(&vocabularyNote, "serious", "형용사", "심각한", "Why so serious?");
	ret = VocabularyNote_GetAt(&vocabularyNote, index);
	printf("%ld, %s, %s, %s, %s\n", index + 1, ret.spelling, ret.wordClass, ret.meaning, ret.example);

	index = Record(&vocabularyNote, "seize", "동사", "붙잡다", "Seize the day, boys.");
	ret = VocabularyNote_GetAt(&vocabularyNote, index);
	printf("%ld, %s, %s, %s, %s\n", index + 1, ret.spelling, ret.wordClass, ret.meaning, ret.example);

	index = Record(&vocabularyNote, "serious", "형용사", "진지한", "serious article");
	ret = VocabularyNote_GetAt(&vocabularyNote, index);
	printf("%ld, %s, %s, %s, %s\n\n", index + 1, ret.spelling, ret.wordClass, ret.meaning, ret.example);

	//6. 철자로 찾기
	FindBySpelling(&vocabularyNote, "serious", &indexes, &count);
	i = 0;
	while (i < count)
	{
		ret = VocabularyNote_GetAt(&vocabularyNote, indexes[i]);
		printf("%ld, %s, %s, %s, %s\n", indexes[i] + 1, ret.spelling, ret.wordClass, ret.meaning, ret.example);
		i++;
	}
	printf("\n");

	if (indexes!=NULL)
	{
		free(indexes);
		indexes = NULL;
	}

	//7. 뜻으로 찾기
	FindByMeaning(&vocabularyNote, "왕", &indexes, &count);
	i = 0;
	while (i < count)
	{
		ret = VocabularyNote_GetAt(&vocabularyNote, indexes[i]);
		printf("%ld, %s, %s, %s, %s\n", indexes[i] + 1, ret.spelling, ret.wordClass, ret.meaning, ret.example);
		i++;
	}
	printf("\n");

	if (indexes != NULL)
	{
		free(indexes);
		indexes = NULL;
	}

	//8. 고치기
	index = Correct(&vocabularyNote, 0, "제왕", "The king of comedy");
	ret = VocabularyNote_GetAt(&vocabularyNote, index);
	printf("%ld, %s, %s, %s, %s\n\n", index + 1, ret.spelling, ret.wordClass, ret.meaning, ret.example);

	//9. 지우기
	index = Erase(&vocabularyNote, 3);
	if (index == -1)
	{
		printf("지워졌습니다.\n\n");
	}

	//10. 정리하기
	Arrange(&vocabularyNote);
	i = 0;
	while (i < vocabularyNote.length)
	{
		ret = VocabularyNote_GetAt(&vocabularyNote, i);
		printf("%ld, %s, %s, %s, %s\n", i + 1, ret.spelling, ret.wordClass, ret.meaning, ret.example);
		i++;
	}
	printf("\n");

	//11. 저장하기
	count = Save(&vocabularyNote);
	printf("%ld개 저장되었습니다.\n\n", count);

	//12. 단어장 지우기
	VocabularyNote_Destroy(&vocabularyNote);

	return 0;
}
#endif

/*
*	명칭 : VocabularyNote_Create
*	기능 : 단어장을 힙에 할당한다.
*	출력 : 없음
*	입력 : 할당량
*/
void VocabularyNote_Create(VocabularyNote* vocabularyNote, Long capacity) {
	Create(&vocabularyNote->words, capacity, sizeof(Word));
	vocabularyNote->capacity = capacity;
	vocabularyNote->length = 0;
}

/*
*	명칭 : VocabularyNote_Destroy
*	기능 : 단어장을 힙에서 할당해제한다.
*	출력 : 없음
*	입력 : 없음
*/
void VocabularyNote_Destroy(VocabularyNote* vocabularyNote) {
	Destroy(&vocabularyNote->words);
}

/*
*	명칭 : VocabularyNote_GetAt
*	기능 : 단어를 추출한다.
*	출력 : 단어
*	입력 : 위치
*/
Word VocabularyNote_GetAt(VocabularyNote* vocabularyNote, Long index) {
	Word word;

	GetAt(&vocabularyNote->words, index, &word, sizeof(Word));

	return word;
}

/*
*	명칭 : Record
*	기능 : 기재한다.
*	출력 : 위치
*	입력 : 철자, 품사, 뜻, 예문
*/
Long Record(VocabularyNote* vocabularyNote, char(*spelling), char(*wordClass), char(*meaning), char(*example)) {
	Long index;
	Word word;

	strcpy(word.spelling, spelling);
	strcpy(word.wordClass, wordClass);
	strcpy(word.meaning, meaning);
	strcpy(word.example, example);

	if (vocabularyNote->length < vocabularyNote->capacity)
	{
		index = Store(&vocabularyNote->words, vocabularyNote->length, &word, sizeof(Word));
	}
	else
	{
		index = AppendFromRear(&vocabularyNote->words, &word, sizeof(Word));
		vocabularyNote->capacity++;
	}
	vocabularyNote->length++;

	return index;
}

/*
*	명칭 : CompareSpelling
*	기능 : 철자로 비교한다.
*	출력 : 반환값
*	입력 : 하나, 다른
*/
int CompareSpellings(void* one, void* other) {
	Word* one_ = (Word*)one;
	char(*other_) = (char(*))other;

	return strcmp(one_->spelling, other_);
}

/*
*	명칭 : FindBySpelling
*	기능 : 철자로 찾는다.
*	출력 : 위치들, 개수
*	입력 : 철자
*/
void FindBySpelling(VocabularyNote* vocabularyNote, char(*spelling), Long* (*indexes), Long* count) {
	LinearSearchDuplicate(&vocabularyNote->words, spelling, indexes, count, sizeof(Word), CompareSpellings);
}

/*
*	명칭 : CompareMeanings
*	기능 : 뜻으로 비교한다.
*	출력 : 반환값
*	입력 : 하나, 다른
*/
int CompareMeanings(void* one, void* other) {
	Word* one_ = (Word*)one;
	char(*other_) = (char(*))other;

	return strcmp(one_->meaning, other_);
}

/*
*	명칭 : FindByMeaning
*	기능 : 뜻으로 찾는다.
*	출력 : 위치들, 개수
*	입력 : 뜻
*/
void FindByMeaning(VocabularyNote* vocabularyNote, char(*meaning), Long* (*indexes), Long* count) {
	LinearSearchDuplicate(&vocabularyNote->words, meaning, indexes, count, sizeof(Word), CompareMeanings);
}

/*
*	명칭 : Correct
*	기능 : 고친다.
*	출력 : 위치
*	입력 : 위치, 뜻, 예문
*/
Long Correct(VocabularyNote* vocabularyNote, Long index, char(*meaning), char(*example)) {
	Word word;

	GetAt(&vocabularyNote->words, index, &word, sizeof(Word));

	strcpy(word.meaning, meaning);
	strcpy(word.example, example);

	index = Modify(&vocabularyNote->words, index, &word, sizeof(Word));

	return index;
}

/*
*	명칭 : Erase
*	기능 : 지운다.
*	출력 : 위치
*	입력 : 위치
*/
Long Erase(VocabularyNote* vocabularyNote, Long index) {
	index = Delete(&vocabularyNote->words, index, sizeof(Word));
	vocabularyNote->length--;
	vocabularyNote->capacity--;

	return index;
}

/*
*	명칭 : CompareWords
*	기능 : 단어끼리 철자로 비교한다.
*	출력 : 반환값
*	입력 : 하나, 다른
*/
int CompareWords(void* one, void* other) {
	Word* one_ = (Word*)one;
	Word* other_ = (Word*)other;

	return strcmp(one_->spelling, other_->spelling);
}

/*
*	명칭 : Arrange
*	기능 : 정리한다.
*	출력 : 없음
*	입력 : 없음
*/
void Arrange(VocabularyNote* vocabalaryNote) {
	InsertSort(&vocabalaryNote->words, sizeof(Word), CompareWords);
}

/*
*	명칭 : Save
*	기능 : 저장한다.
*	출력 : 개수
*	입력 : 없음
*/
Long Save(VocabularyNote* vocabularyNote) {
	Long i = 0;
	FILE* file;
	Word word;

	file = fopen("Words.dat", "wb");
	if (file != NULL)
	{
		while (i < vocabularyNote->length)
		{
			GetAt(&vocabularyNote->words, i, &word, sizeof(Word));
			fwrite(&word, sizeof(Word), 1, file);
			i++;
		}
		fclose(file);
	}

	return vocabularyNote->length;
}

/*
*	명칭 : Load
*	기능 : 적재한다.
*	출력 : 개수
*	입력 : 없음
*/
Long Load(VocabularyNote* vocabularyNote) {
	FILE* file;
	Word word;
	size_t flag;

	file = fopen("Words.dat", "rb");
	if (file != NULL)
	{
		flag = fread(&word, sizeof(Word), 1, file);
		while (!feof(file) && flag != 0)
		{
			if (vocabularyNote->length < vocabularyNote->capacity)
			{
				Store(&vocabularyNote->words, vocabularyNote->length, &word, sizeof(Word));
			}
			else
			{
				AppendFromRear(&vocabularyNote->words, &word, sizeof(Word));
				vocabularyNote->capacity++;
			}
			vocabularyNote->length++;

			flag = fread(&word, sizeof(Word), 1, file);
		}
		fclose(file);
	}

	return vocabularyNote->length;
}