#include "RecordCardSet.h"
#include "WordCardSet.h"

#include <stdio.h>
#include <string.h>

#pragma warning(disable:4996)

int main(int argc, char* argv[]) {
	WordCardSet wordCardSet;
	RecordCardSet recordCardSet;
	WordCard* wordCardLink;
	WordCard wordCard1 = { "geez", "감탄사", "아이고" , "geez!" };
	WordCard wordCard2 = { "ouch", "감탄사", "아이고" , "ouch!" };
	WordCard wordCard3 = { "abstract", "형용사", "추상적인" , "abstract nonsence" };
	WordCard wordCard4 = { "art", "명사", "기술" , "The art of war" };
	WordCard wordCard5 = { "art", "명사", "예술" , "art school" };
	Long index = 0;
	RecordCard recordCard;
	WordCard wordCard;
	Long count;
	WordCard* previous = NULL;

	//1. 단어카드집을 만든다.
	WordCardSet_Create(&wordCardSet);

	//2. 기록카드집을 2로 만든다.
	RecordCardSet_Create(&recordCardSet, 2);

	//3. 단어카드집에서 적재한다.
	count = Load(&wordCardSet);
	printf("3. 단어카드가 %ld개 적재되었습니다.\n", count);
	if (count > 0)
	{
		wordCardLink = WordCardSet_First(&wordCardSet);
		while (wordCardLink != previous)
		{
			printf("%s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);
			previous = wordCardLink;
			wordCardLink = WordCardSet_Next(&wordCardSet);
		}
	}
	printf("\n");

	//4. 기록카드집에서 적재한다.
	count = RecordCardSet_Load(&recordCardSet, &wordCardSet);
	printf("4. 기록카드가 %ld개 적재되었습니다.\n", count);
	if (count > 0)
	{
		while (index < count)
		{
			recordCard = RecordCardSet_GetAt(&recordCardSet, index);
			printf("%s, %ld, %ld, %s, %s, %s, %s\n", recordCard.record.spelling, recordCard.record.tryCount, recordCard.record.correctCount, recordCard.wordCardLink->word.spelling, recordCard.wordCardLink->word.wordClass, recordCard.wordCardLink->word.meaning, recordCard.wordCardLink->word.example);
			index++;
		}
	}
	printf("\n");

	//5. 단어카드집에서 "geez", "감탄사", "아이고", "geez!“로 끼운다.
	wordCardLink = TakeIn(&wordCardSet, wordCard1);
	printf("5. %s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	//6. 기록카드를 기재한다.
	index = RecordCardSet_Record(&recordCardSet, wordCardLink);
	recordCard = RecordCardSet_GetAt(&recordCardSet, index);
	printf("6. %s, %ld, %ld, %s, %s, %s, %s\n\n", recordCard.record.spelling, recordCard.record.tryCount, recordCard.record.correctCount, recordCard.wordCardLink->word.spelling, recordCard.wordCardLink->word.wordClass, recordCard.wordCardLink->word.meaning, recordCard.wordCardLink->word.example);

	//7. 단어카드집에서 "ouch", "감탄사", "아이고", "ouch!"로 끼운다.
	wordCardLink = TakeIn(&wordCardSet, wordCard2);
	printf("7. %s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	//8. 기록카드를 기재한다.
	index = RecordCardSet_Record(&recordCardSet, wordCardLink);
	recordCard = RecordCardSet_GetAt(&recordCardSet, index);
	printf("8. %s, %ld, %ld, %s, %s, %s, %s\n\n", recordCard.record.spelling, recordCard.record.tryCount, recordCard.record.correctCount, recordCard.wordCardLink->word.spelling, recordCard.wordCardLink->word.wordClass, recordCard.wordCardLink->word.meaning, recordCard.wordCardLink->word.example);

	//9. 단어카드집에서 "abstract", "형용사", "추상적인", "abstract nonsence"로 끼운다.
	wordCardLink = TakeIn(&wordCardSet, wordCard3);
	printf("9. %s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);
	
	//10. 기록카드를 기재한다.
	index = RecordCardSet_Record(&recordCardSet, wordCardLink);
	recordCard = RecordCardSet_GetAt(&recordCardSet, index);
	printf("10. %s, %ld, %ld, %s, %s, %s, %s\n\n", recordCard.record.spelling, recordCard.record.tryCount, recordCard.record.correctCount, recordCard.wordCardLink->word.spelling, recordCard.wordCardLink->word.wordClass, recordCard.wordCardLink->word.meaning, recordCard.wordCardLink->word.example);

	//11. 단어카드집에서 "art", "명사", "기술", "The art of war"로 끼운다.
	wordCardLink = TakeIn(&wordCardSet, wordCard4);
	printf("11. %s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	//12. 기록카드를 기재한다.
	index = RecordCardSet_Record(&recordCardSet, wordCardLink);
	recordCard = RecordCardSet_GetAt(&recordCardSet, index);
	printf("12. %s, %ld, %ld, %s, %s, %s, %s\n\n", recordCard.record.spelling, recordCard.record.tryCount, recordCard.record.correctCount, recordCard.wordCardLink->word.spelling, recordCard.wordCardLink->word.wordClass, recordCard.wordCardLink->word.meaning, recordCard.wordCardLink->word.example);

	//13. 단어카드집에서 "art", "명사", "예술", "art school"로 끼운다.
	wordCardLink = TakeIn(&wordCardSet, wordCard5);
	printf("13. %s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	//14. 기록카드를 기재한다.
	index = RecordCardSet_Record(&recordCardSet, wordCardLink);
	recordCard = RecordCardSet_GetAt(&recordCardSet, index);
	printf("14. %s, %ld, %ld, %s, %s, %s, %s\n\n", recordCard.record.spelling, recordCard.record.tryCount, recordCard.record.correctCount, recordCard.wordCardLink->word.spelling, recordCard.wordCardLink->word.wordClass, recordCard.wordCardLink->word.meaning, recordCard.wordCardLink->word.example);

	//15. 단어카드집에서 첫번째로 이동한다. (geez)
	wordCardLink = WordCardSet_First(&wordCardSet);
	printf("15. %s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	//16. 단어카드집에서 첫번째 단어카드를 꺼낸다.
	wordCard = TakeOut(&wordCardSet, wordCardLink);
	printf("16. %s, %s, %s, %s\n", wordCard.word.spelling, wordCard.word.wordClass, wordCard.word.meaning, wordCard.word.example);

	//17. 기록카드집에서 꺼낸 단어카드의 기록카드를 찾는다.
	index = RecordCardSet_Find(&recordCardSet, wordCardLink);
	recordCard = RecordCardSet_GetAt(&recordCardSet, index);
	printf("17. %s, %ld, %ld\n\n", recordCard.record.spelling, recordCard.record.tryCount, recordCard.record.correctCount);

	//18. 기록카드를 지운다.
	index = Erase(&recordCardSet, index);
	if (index == -1)
	{
		printf("18. 지워졌습니다. %ld, %ld\n\n", recordCardSet.capacity, recordCardSet.length);
	}

	//19. 기록카드집에서 마지막 단어카드의 기록카드를 찾는다. (ouch)
	wordCardLink = WordCardSet_Last(&wordCardSet);
	index = RecordCardSet_Find(&recordCardSet, wordCardLink);
	recordCard = RecordCardSet_GetAt(&recordCardSet, index);
	printf("19. %s, %ld, %ld\n\n", recordCard.record.spelling, recordCard.record.tryCount, recordCard.record.correctCount);

	//20. 기록카드집에서 마지막 단어카드를 정답으로 기록한다.
	index = Score(&recordCardSet, index, 1);
	recordCard = RecordCardSet_GetAt(&recordCardSet, index);
	printf("20. %s, %ld, %ld\n\n", recordCard.record.spelling, recordCard.record.tryCount, recordCard.record.correctCount);

	//21. 기록카드집에서 마지막 단어카드를 오답으로 기록한다.
	index = Score(&recordCardSet, index, 0);
	recordCard = RecordCardSet_GetAt(&recordCardSet, index);
	printf("21. %s, %ld, %ld\n\n", recordCard.record.spelling, recordCard.record.tryCount, recordCard.record.correctCount);

	//22. 단어카드집을 내보낸다.
	count = Export(&wordCardSet, "C:\\parkcom\\binaryTree\\indexCardSet241011\\indexCardSet241011\\wordCardSet", "Test");
	printf("22. 단어카드 %ld개 내보냈습니다.\n", count);

	//23. 기록카드집을 내보낸다.
	count = RecordCardSet_Export(&recordCardSet, "C:\\parkcom\\binaryTree\\indexCardSet241011\\indexCardSet241011\\wordCardSet", "Test");
	printf("23. 기록카드 %ld개 내보냈습니다.\n\n", count);

	//24. 단어카드집을 가져온다.
	count = Import(&wordCardSet, "C:\\parkcom\\binaryTree\\indexCardSet241011\\indexCardSet241011\\wordCardSet\\Test.dat");
	printf("24. 단어카드 %ld개 가져왔습니다.\n", count);

	//25. 기록카드집을 가져온다.
	count = RecordCardSet_Import(&recordCardSet, &wordCardSet, "C:\\parkcom\\binaryTree\\indexCardSet241011\\indexCardSet241011\\wordCardSet\\Test.dat");
	printf("25. 기록카드 %ld개 가져왔습니다.\n", count);
	if (count > 0)
	{
		index = 0;
		while (index < recordCardSet.length)
		{
			recordCard = RecordCardSet_GetAt(&recordCardSet, index);
			printf("%s, %ld, %ld, %s, %s, %s, %s\n", recordCard.record.spelling, recordCard.record.tryCount, recordCard.record.correctCount, recordCard.wordCardLink->word.spelling, recordCard.wordCardLink->word.wordClass, recordCard.wordCardLink->word.meaning, recordCard.wordCardLink->word.example);
			index++;
		}
	}
	printf("\n");

	//26. 단어카드집을 저장한다.
	count = Save(&wordCardSet);
	printf("26. 단어카드가 %ld개 저장되었습니다.\n", count);

	//27. 기록카드집을 저장한다.
	count = RecordCardSet_Save(&recordCardSet);
	printf("27. 기록카드가 %ld개 저장되었습니다.\n", count);

	//28. 기록카드집을 비운다.
	RecordCardSet_Clear(&recordCardSet);
	printf("28. %ld, %ld, %ld\n\n", recordCardSet.recordCards.front, recordCardSet.capacity, recordCardSet.length);

	//29. 기록카드집을 지운다.
	RecordCardSet_Destroy(&recordCardSet);

	//30. 단어카드집을 지운다.
	WordCardSet_Destroy(&wordCardSet);

	return 0;
}


/*
*	명칭 : RecordCardSet_Create
*	기능 : 기록카드집을 만든다.
*	출력 : 없음
*	입력 : 할당량
*/
void RecordCardSet_Create(RecordCardSet* recordCardSet, Long capacity) {
	Array_Create(&recordCardSet->recordCards, capacity, sizeof(RecordCard));
	recordCardSet->capacity = capacity;
	recordCardSet->length = 0;
}

/*
*	명칭 : RecordCardSet_Load
*	기능 : 기록카드집을 적재한다.
*	출력 : 개수
*	입력 : 없음
*/
Long RecordCardSet_Load(RecordCardSet* recordCardSet, WordCardSet* wordCardSet) {
	FILE* file;
	size_t flag;
	Record record;
	Node* node;
	WordCard* wordCardLink;
	RecordCard recordCard;
	Node* previous = NULL;

	file = fopen("Records.dat", "rb");

	if (file != NULL)
	{
		node = First(&wordCardSet->wordCards);
		if (node != NULL)
		{
			wordCardSet->current = (WordCard*)(node + 1);
		}

		flag = fread(&record, sizeof(Record), 1, file);
		while (!feof(file) && flag != 0 && node != previous)
		{
			//기록카드를 만든다.
			recordCard.record = record;
			wordCardLink = (WordCard*)(node + 1);
			recordCard.wordCardLink = wordCardLink;

			//기록카드를 기재한다.
			if (recordCardSet->length < recordCardSet->capacity)
			{
				Store(&recordCardSet->recordCards, recordCardSet->length, &recordCard, sizeof(RecordCard));
			}
			else
			{
				AppendFromRear(&recordCardSet->recordCards, &recordCard, sizeof(RecordCard));
				(recordCardSet->capacity)++;
			}
			(recordCardSet->length)++;

			//다음 기록카드를 읽는다.
			previous = node;
			node = Next(&wordCardSet->wordCards);
			wordCardSet->current = (WordCard*)(node + 1);
			flag = fread(&record, sizeof(Record), 1, file);
		}
		fclose(file);
	}

	return recordCardSet->length;
}

/*
*	명칭 : RecordCardSet_Record
*	기능 : 기록카드집에 기록카드를 기재한다.
*	출력 : 첨자
*	입력 : 단어카드링크
*/
Long RecordCardSet_Record(RecordCardSet* recordCardSet, WordCard* wordCardLink) {
	Long index;
	RecordCard recordCard;

	strcpy(recordCard.record.spelling, wordCardLink->word.spelling);
	recordCard.record.tryCount = 0;
	recordCard.record.correctCount = 0;
	recordCard.wordCardLink = wordCardLink;

	if (recordCardSet->length < recordCardSet->capacity)
	{
		index = Store(&recordCardSet->recordCards, recordCardSet->length, &recordCard, sizeof(RecordCard));
	}
	else
	{
		index = AppendFromRear(&recordCardSet->recordCards, &recordCard, sizeof(RecordCard));
		(recordCardSet->capacity)++;
	}
	(recordCardSet->length)++;

	return index;
}

/*
*	명칭 : Erase
*	기능 : 기록카드집에서 기록카드를 지운다.
*	출력 : 첨자
*	입력 : 첨자
*/
Long Erase(RecordCardSet* recordCardSet, Long index) {
	index = Array_Delete(&recordCardSet->recordCards, index, sizeof(RecordCard));
	(recordCardSet->length)--;
	(recordCardSet->capacity)--;

	return index;
}

/*
*	명칭 : Score
*	기능 : 기록카드집에서 기록카드에 기록한다.
*	출력 : 첨자
*	입력 : 첨자, 정답여부
*/
Long Score(RecordCardSet* recordCardSet, Long index, Long isCorrect) {
	RecordCard recordCard;

	Array_GetAt(&recordCardSet->recordCards, index, &recordCard, sizeof(RecordCard));
	(recordCard.record.tryCount)++;
	recordCard.record.correctCount += isCorrect;

	index = Modify(&recordCardSet->recordCards, index, &recordCard, sizeof(RecordCard));

	return index;
}

/*
*	명칭 : RecordCardSet_Find
*	기능 : 기록카드집에서 기록카드의 첨자를 찾는다.
*	출력 : 첨자
*	입력 : 단어카드링크
*/
Long RecordCardSet_Find(RecordCardSet* recordCardSet, WordCard* wordCardLink) {
	Long index;
	RecordCard recordCard;

	recordCard.wordCardLink = wordCardLink;
	index = Array_LinearSearchUnique(&recordCardSet->recordCards, &recordCard, sizeof(recordCard), CompareRecordCards);

	return index;
}

/*
*	명칭 : RecordCardSet_GetAt
*	기능 : 기록카드집에서 첨자번째 기록카드를 얻는다.
*	출력 : 기록카드
*	입력 : 첨자
*/
RecordCard RecordCardSet_GetAt(RecordCardSet* recordCardSet, Long index) {
	RecordCard recordCard;

	Array_GetAt(&recordCardSet->recordCards, index, &recordCard, sizeof(RecordCard));

	return recordCard;
}

/*
*	명칭 : RecordCardSet_Import
*	기능 : 기록카드집을 내보낸다.
*	출력 : 개수
*	입력 : 파일명
*/
Long RecordCardSet_Import(RecordCardSet* recordCardSet, WordCardSet* wordCardSet, char(*name)) {
	FILE* file;
	char* start;
	size_t flag;
	Record record;
	Node* node;
	Node* previous = NULL;
	WordCard* wordCardLink;
	RecordCard recordCard;
	Long count = 0;
	Long i = 0;
	char fileName[256];

	start = strstr(name, ".dat");
	while (name + i != start)
	{
		fileName[i] = name[i];
		i++;
	}
	fileName[i] = '\0';

	strcat(fileName, "Records.dat");

	file = fopen(fileName, "rb");

	if (file != NULL)
	{
		//현재 기록카드집의 마지막을 구한다.
		Array_GetAt(&recordCardSet->recordCards, recordCardSet->length - 1, &recordCard, sizeof(RecordCard));
		wordCardLink = recordCard.wordCardLink;
		node = LinearSearchUnique(&wordCardSet->wordCards, wordCardLink, CompareIndexes);

		//단어카드집에서 현재 마지막의 다음으로 이동한다.
		node = Move(&wordCardSet->wordCards, node);
		node = Next(&wordCardSet->wordCards);
		wordCardSet->current = (WordCard*)(node + 1);

		flag = fread(&record, sizeof(Record), 1, file);
		while (!feof(file) && flag != 0 && node != NULL)
		{
			wordCardLink = (WordCard*)(node + 1);
			recordCard.record = record;
			recordCard.wordCardLink = wordCardLink;
			
			if (recordCardSet->length < recordCardSet->capacity)
			{
				Store(&recordCardSet->recordCards, recordCardSet->length, &recordCard, sizeof(RecordCard));
			}
			else
			{
				AppendFromRear(&recordCardSet->recordCards, &recordCard, sizeof(RecordCard));
				(recordCardSet->capacity)++;
			}
			(recordCardSet->length)++;
			count++;

			previous = node;
			node = Next(&wordCardSet->wordCards);
			wordCardSet->current = (WordCard*)(node + 1);
			flag = fread(&record, sizeof(Record), 1, file);
		}
		fclose(file);
	}

	return count;
}

/*
*	명칭 : RecordCardSet_Export
*	기능 : 기록카드집을 내보낸다.
*	출력 : 개수
*	입력 : 파일명
*/
Long RecordCardSet_Export(RecordCardSet* recordCardSet, char(*path), char(*name)) {
	FILE* file;
	char fileName[256];
	Long index = 0;
	RecordCard recordCard;

	sprintf(fileName, "%s\\%sRecords.dat", path, name);
	file = fopen(fileName, "wb");

	if (file != NULL)
	{
		while (index < recordCardSet->length)
		{
			Array_GetAt(&recordCardSet->recordCards, index, &recordCard, sizeof(RecordCard));
			fwrite(&recordCard.record, sizeof(Record), 1, file);
			index++;
		}
		fclose(file);
	}

	return index;
}

/*
*	명칭 : RecordCardSet_TakeOutAll
*	기능 : 기록카드집을 비운다.
*	출력 : 없음
*	입력 : 없음
*/
void RecordCardSet_Clear(RecordCardSet* recordCardSet) {
	Clear(&recordCardSet->recordCards);
	recordCardSet->capacity = 0;
	recordCardSet->length = 0;
}

/*
*	명칭 : RecordCardSet_Save
*	기능 : 기록카드집을 저장한다.
*	출력 : 개수
*	입력 : 없음
*/
Long RecordCardSet_Save(RecordCardSet* recordCardSet) {
	FILE* file;
	RecordCard recordCard;
	Long index = 0;
	Record record;

	file = fopen("Records.dat", "wb");

	if (file != NULL)
	{
		while (index < recordCardSet->length)
		{
			Array_GetAt(&recordCardSet->recordCards, index, &recordCard, sizeof(RecordCard));
			record = recordCard.record;
			fwrite(&record, sizeof(Record), 1, file);
			index++;
		}
		fclose(file);
	}

	return recordCardSet->length;
}

/*
*	명칭 : RecordCardSet_Destroy
*	기능 : 기록카드집을 지운다.
*	출력 : 없음
*	입력 : 없음
*/
void RecordCardSet_Destroy(RecordCardSet* recordCardSet) {
	Array_Destroy(&recordCardSet->recordCards);
}

/*
*	명칭 : CompareRecordCards
*	기능 : 기록카드의 단어카드링크끼리 비교한다.
*	출력 : 비교값
*	입력 : 하나, 다른
*/
int CompareRecordCards(void* one, void* other) {
	RecordCard* one_ = (RecordCard*)one;
	RecordCard* other_ = (RecordCard*)other;
	int ret = 1;

	if (one_->wordCardLink == other_->wordCardLink)
	{
		ret = 0;
	}

	return ret;
}