#ifndef _INDEXCARDSET_H
#define _INDEXCARDSET_H
#include "BinaryTree.h"

typedef struct _indexCard IndexCard;

typedef struct _wordCard WordCard;

typedef struct _indexCardSet {
	BinaryTree indexCards;
	Long length;
}IndexCardSet;

void IndexCardSet_Create(IndexCardSet* indexCardSet);

IndexCard* IndexCardSet_TakeIn(IndexCardSet* indexCardSet, WordCard* wordCardLink);
IndexCard* IndexCardSet_TakeOut(IndexCardSet* indexCardSet, char alphabet, WordCard* wordCardLink);
IndexCard* IndexCardSet_Find(IndexCardSet* indexCardSet, char alphabet);
void IndexCardSet_Arrange(IndexCardSet* indexCardSet);
void Node_Arrange(BinaryNode* node);

void MakeList(IndexCardSet* indexCardSet, IndexCard* (*indexCards), Long* count);

void IndexCardSet_TakeOutAll(IndexCardSet* indexCardSet);

void IndexCardSet_Destroy(IndexCardSet* indexCardSet);
void Node_DestroyArray(BinaryNode* node);

int CompareIndexCards(void* one, void* other);

#endif // !_INDEXCARDSET_H
