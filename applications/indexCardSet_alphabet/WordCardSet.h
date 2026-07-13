#ifndef _WORDCARDSET_H
#define _WORDCARDSET_H
#include "LinkedList.h"

typedef struct _word {
	char spelling[32];
	char wordClass[8];
	char meaning[32];
	char example[256];
}Word;

typedef struct _wordCard {
	Word word;
}WordCard;

typedef struct _wordCardSet {
	LinkedList wordCards;
	Long length;
	WordCard* current;
}WordCardSet;

void WordCardSet_Create(WordCardSet* wordCardSet);
Long Load(WordCardSet* wordCardSet);

WordCard* TakeIn(WordCardSet* wordCardSet, WordCard wordCard);
void FindBySpelling(WordCardSet* wordCardSet, char(*spelling), WordCard** (*indexes), Long* count);
void FindByMeaning(WordCardSet* wordCardSet, char(*meaning), WordCard** (*indexes), Long* count);
WordCard TakeOut(WordCardSet* wordCardSet, WordCard* index);

WordCard* WordCardSet_First(WordCardSet* wordCardSet);
WordCard* WordCardSet_Previous(WordCardSet* wordCardSet);
WordCard* WordCardSet_Next(WordCardSet* wordCardSet);
WordCard* WordCardSet_Last(WordCardSet* wordCardSet);
WordCard* WordCardSet_Move(WordCardSet* wordCardSet, WordCard *index);

void TakeOutAll(WordCardSet* wordCardSet);
Long Import(WordCardSet* wordCardSet, char(*name));
Long Export(WordCardSet* wordCardSet, char(*path), char(*name));

WordCard* PickRandom(WordCardSet* wordCardSet);
void ConvertExample(WordCardSet* wordCardSet, WordCard* wordCardLink, char(*example));

Long Save(WordCardSet* wordCardSet);
void WordCardSet_Destroy(WordCardSet* wordCardSet);

int CompareSpellings(void* one, void* other);
int CompareMeanings(void* one, void* other);
int CompareIndexes(void* one, void* other);

#endif // !_WORDCARDSET_H
