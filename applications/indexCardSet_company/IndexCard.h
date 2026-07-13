#ifndef _INDEXCARD_H
#define _INDEXCARD_H
#include "Array.h"
#include "BusinessCardBook.h"

typedef struct _indexCard {
	char name[32];
	Array businessCards;
	Long capacity;
	Long length;
}IndexCard;

void IndexCard_Create(IndexCard* indexCard, char(*name), Long capacity);

Long IndexCard_TakeIn(IndexCard* indexCard, BusinessCard *businessCardLink);
Long IndexCard_TakeOut(IndexCard* indexCard, Long index);
Long IndexCard_Find(IndexCard* indexCard, BusinessCard *businessCardLink);
void IndexCard_Arrange(IndexCard* indexCard);

BusinessCard* IndexCard_GetAt(IndexCard* indexCard, Long index);

void IndexCard_Destroy(IndexCard* indexCard);

int CompareBusinessCardLinks(void* one, void* other);
int CompareBusinessCards(void* one, void* other);

#endif // !_INDEXCARD_H
