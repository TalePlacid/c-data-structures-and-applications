#ifndef _INDEXCARDSET_H
#define _INDEXCARDSET_H
#include "BinaryTree.h"

typedef struct _indexCardSet {
	BinaryTree indexCards;
	Long length;
}IndexCardSet;

typedef struct _businessCard BusinessCard;

typedef struct _indexCard IndexCard;

void IndexCardSet_Create(IndexCardSet* indexCardSet);

IndexCard* IndexCardSet_TakeIn(IndexCardSet* indexCardSet, BusinessCard* businessCardLink);
IndexCard* IndexCardSet_TakeOut(IndexCardSet* indexCardSet, char (*name), BusinessCard* businessCardLink);
IndexCard* IndexCardSet_Find(IndexCardSet* indexCardSet, char (*name));
void IndexCardSet_Arrange(IndexCardSet* indexCardSet);
void Node_Arrange(BinaryNode* node);
void MakeList(IndexCardSet* indexCardSet, IndexCard* (*indexCards), Long* count);

void IndexCardSet_Destroy(IndexCardSet* indexCardSet);
void Node_DestroyArray(BinaryNode* node);

int CompareIndexCards(void* one, void* other);

#endif // !_INDEXCARD_H
