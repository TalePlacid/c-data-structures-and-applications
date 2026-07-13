#ifndef _RECORDCARDSET_H
#define _RECORDCARDSET_H
#include "Array.h"

typedef unsigned long int Long;

typedef struct _record {
	char spelling[32];
	Long tryCount;
	Long correctCount;
}Record;

typedef struct _wordCard WordCard;

typedef struct _recordCard {
	Record record;
	WordCard* wordCardLink;
}RecordCard;

typedef struct _recordCardSet {
	Array recordCards;
	Long capacity;
	Long length;
}RecordCardSet;

typedef struct _wordCardSet WordCardSet;

void RecordCardSet_Create(RecordCardSet* recordCardSet, Long capacity);
Long RecordCardSet_Load(RecordCardSet* recordCardSet, WordCardSet* wordCardSet);

Long RecordCardSet_Record(RecordCardSet* recordCardSet, WordCard* wordCardLink);
Long Erase(RecordCardSet* recordCardSet, Long index);
Long Score(RecordCardSet* recordCardSet, Long index, Long isCorrect);
Long RecordCardSet_Find(RecordCardSet* recordCardSet, WordCard* wordCardLink);

RecordCard RecordCardSet_GetAt(RecordCardSet* recordCardSet, Long index);

Long RecordCardSet_Import(RecordCardSet* recordCardSet, WordCardSet* wordCardSet, char(*name));
Long RecordCardSet_Export(RecordCardSet* recordCardSet, char(*path), char(*name));
void RecordCardSet_Clear(RecordCardSet* recordCardSet);

Long RecordCardSet_Save(RecordCardSet* recordCardSet);
void RecordCardSet_Destroy(RecordCardSet* recordCardSet);

int CompareRecordCards(void* one, void* other);

#endif // !_RECORDCARDSET_H
