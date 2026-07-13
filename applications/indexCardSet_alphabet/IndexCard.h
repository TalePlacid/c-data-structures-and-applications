#ifndef _INDEXCARD_H
#define _INDEXCARD_H
#include "Array.h"

typedef struct _wordCard WordCard;

typedef struct _index {
	char alphabet;
}Index;

typedef struct _indexCard {
	Index index;
	Array wordCards;
	Long capacity;
	Long length;
}IndexCard;

void IndexCard_Create(IndexCard* indexCard, char alphabet, Long capacity);

Long IndexCard_TakeIn(IndexCard* indexCard, WordCard* wordCardLink);
Long IndexCard_TakeOut(IndexCard* indexCard, Long index);
Long IndexCard_Find(IndexCard* indexCard, WordCard* wordCardLink);
void IndexCard_Arrange(IndexCard* indexCard);

WordCard* IndexCard_GetAt(IndexCard* indexCard, Long index);

void IndexCard_Destroy(IndexCard* indexCard);

int CompareWordCardLinks(void* one, void* other);
int CompareWordCards(void* one, void* other);

#endif // !_INDEXCARD_H
