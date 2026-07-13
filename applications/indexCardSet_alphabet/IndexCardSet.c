#include "IndexCardSet.h"
#include "IndexCard.h"
#include "WordCardSet.h"

#include <stdio.h>
#include <stdlib.h>

#pragma warning(disable:4996)

#if 0
int main(int argc, char* argv[]) {
	WordCardSet wordCardSet;
	IndexCardSet indexCardSet;
	Long count;
	WordCard* wordCardLink;
	WordCard wordCard;
	WordCard wordCard1 = { "geez", "감탄사", "아이고" , "geez!" };
	WordCard wordCard2 = { "ouch", "감탄사", "아이고" , "ouch!" };
	WordCard wordCard3 = { "abstract", "형용사", "추상적인" , "abstract nonsence" };
	WordCard wordCard4 = { "art", "명사", "기술" , "The art of war" };
	WordCard wordCard5 = { "art", "명사", "예술" , "art school" };
	IndexCard* indexCardLink;
	Long i = 0;
	WordCard* (*indexes);
	IndexCard(*indexCards);
	Long j;
	WordCard* previous = NULL;
	char example[256];

	//1. 단어카드집을 만든다.
	WordCardSet_Create(&wordCardSet);

	//2. 색인카드집을 만든다.
	IndexCardSet_Create(&indexCardSet);

	//3~12. 단어카드와 색인카드를 끼운다.
	wordCardLink = TakeIn(&wordCardSet, wordCard1);
	printf("3. %s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	indexCardLink = IndexCardSet_TakeIn(&indexCardSet, wordCardLink);
	printf("4.\n");
	while (i < indexCardLink->length)
	{
		wordCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);
		i++;
	}
	printf("\n");

	wordCardLink = TakeIn(&wordCardSet, wordCard2);
	printf("5. %s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	indexCardLink = IndexCardSet_TakeIn(&indexCardSet, wordCardLink);
	printf("6.\n");
	i = 0;
	while (i < indexCardLink->length)
	{
		wordCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);
		i++;
	}
	printf("\n");

	wordCardLink = TakeIn(&wordCardSet, wordCard3);
	printf("7. %s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	indexCardLink = IndexCardSet_TakeIn(&indexCardSet, wordCardLink);
	printf("8.\n");
	i = 0;
	while (i < indexCardLink->length)
	{
		wordCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);
		i++;
	}
	printf("\n");

	wordCardLink = TakeIn(&wordCardSet, wordCard4);
	printf("9. %s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	indexCardLink = IndexCardSet_TakeIn(&indexCardSet, wordCardLink);
	printf("10.\n");
	i = 0;
	while (i < indexCardLink->length)
	{
		wordCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);
		i++;
	}
	printf("\n");

	wordCardLink = TakeIn(&wordCardSet, wordCard5);
	printf("11. %s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	indexCardLink = IndexCardSet_TakeIn(&indexCardSet, wordCardLink);
	printf("12.\n");
	i = 0;
	while (i < indexCardLink->length)
	{
		wordCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);
		i++;
	}
	printf("\n");

	//13. 철자로 찾는다.
	FindBySpelling(&wordCardSet, "art", &indexes, &count);
	printf("13.\n");
	i = 0;
	while (i < count)
	{
		printf("%s, %s, %s, %s\n", indexes[i]->word.spelling, indexes[i]->word.wordClass, indexes[i]->word.meaning, indexes[i]->word.example);
		i++;
	}
	printf("\n");

	//14. 검색결과중 첫번째 위치로 이동한다.
	wordCardLink = WordCardSet_Move(&wordCardSet, indexes[0]);
	printf("14. %s, %s, %s, %s\n\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	if (indexes != NULL)
	{
		free(indexes);
		indexes = NULL;
	}

	//15. 뜻으로 찾는다.
	FindByMeaning(&wordCardSet, "아이고", &indexes, &count);
	printf("15.\n");
	i = 0;
	while (i < count)
	{
		printf("%s, %s, %s, %s\n", indexes[i]->word.spelling, indexes[i]->word.wordClass, indexes[i]->word.meaning, indexes[i]->word.example);
		i++;
	}
	printf("\n");

	//16. 검색결과중 두번째를 꺼낸다.
	wordCard = TakeOut(&wordCardSet, indexes[1]);
	printf("16. %s, %s, %s, %s\n", wordCard.word.spelling, wordCard.word.wordClass, wordCard.word.meaning, wordCard.word.example);

	//17. 색인카드집에서 꺼낸다.
	indexCardLink = IndexCardSet_TakeOut(&indexCardSet, wordCard.word.spelling[0], indexes[1]);
	if (indexCardLink == NULL)
	{
		printf("17. 지워졌습니다.\n\n");
	}

	if (indexes != NULL)
	{
		free(indexes);
	}

	//18. 정리한다.
	IndexCardSet_Arrange(&indexCardSet);

	MakeList(&indexCardSet, &indexCards, &count);

	printf("18.\n");
	i = 0;
	while (i < count)
	{
		printf("[%c]\n", indexCards[i].index.alphabet);
		j = 0;
		while (j < indexCards[i].length)
		{
			wordCardLink = IndexCard_GetAt(indexCards + i, j);
			printf("%s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);
			j++;
		}
		i++;
	}
	printf("\n");

	if (indexCards != NULL)
	{
		free(indexCards);
		indexCards = NULL;
	}

	//19. 첫번째 위치로 이동한다.
	wordCardLink = WordCardSet_First(&wordCardSet);
	printf("19. %s, %s, %s, %s\n\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	//20. 다음 위치로 이동한다.
	wordCardLink = WordCardSet_Next(&wordCardSet);
	printf("20. %s, %s, %s, %s\n\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	//21. 이전 위치로 이동한다.
	wordCardLink = WordCardSet_Previous(&wordCardSet);
	printf("21. %s, %s, %s, %s\n\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	//22. 마지막 위치로 이동한다.
	wordCardLink = WordCardSet_Last(&wordCardSet);
	printf("22. %s, %s, %s, %s\n\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);

	//23. 색인카드집에서 찾는다.
	indexCardLink = IndexCardSet_Find(&indexCardSet, 'g');
	printf("23.\n");
	i = 0;
	while (i < indexCardLink->length)
	{
		wordCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);
		i++;
	}
	printf("\n");

	//24. 단어카드모음을 내보낸다.
	count = Export(&wordCardSet, "Mine");
	printf("24. %ld개 내보냈습니다.\n\n", count);

	//25. 단어카드모음을 가져온다.
	count = Import(&wordCardSet, "Mine");

	wordCardLink = WordCardSet_First(&wordCardSet);
	printf("25.\n");
	while (wordCardLink != previous)
	{
		printf("%s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);
		previous = wordCardLink;
		wordCardLink = WordCardSet_Next(&wordCardSet);
	}
	printf("\n");

	//26. 색인카드집을 비운다.
	IndexCardSet_TakeOutAll(&indexCardSet);
	if (indexCardSet.length == 0)
	{
		printf("26. 지워졌습니다.\n\n");
	}

	//27. 처음부터 끝까지 색인카드집에서 끼운다.
	wordCardLink = WordCardSet_First(&wordCardSet);
	previous = NULL;
	while (wordCardLink != previous)
	{
		IndexCardSet_TakeIn(&indexCardSet, wordCardLink);
		previous = wordCardLink;
		wordCardLink = WordCardSet_Next(&wordCardSet);
	}

	IndexCardSet_Arrange(&indexCardSet);
	MakeList(&indexCardSet, &indexCards, &count);

	printf("27.\n");
	i = 0;
	while (i < count)
	{
		printf("[%c]\n", indexCards[i].index.alphabet);
		j = 0;
		while (j < indexCards[i].length)
		{
			wordCardLink = IndexCard_GetAt(indexCards + i, j);
			printf("%s, %s, %s, %s\n", wordCardLink->word.spelling, wordCardLink->word.wordClass, wordCardLink->word.meaning, wordCardLink->word.example);
			j++;
		}
		i++;
	}
	printf("\n");

	if (indexCards != NULL)
	{
		free(indexCards);
	}

	//28. 강조된 예문을 만든다.
	wordCardLink = WordCardSet_First(&wordCardSet);
	ConvertExample(&wordCardSet, wordCardLink, example);
	printf("28.\n");
	printf("%s\n", wordCardLink->word.example);
	printf("%s\n\n", example);

	//29. 단어카드집을 비운다.
	TakeOutAll(&wordCardSet);
	if (wordCardSet.length == 0)
	{
		printf("28. 지워졌습니다.\n\n");
	}

	//30. 색인카드집을 지운다.
	IndexCardSet_Destroy(&indexCardSet);

	//31. 단어카드집을 지운다.
	WordCardSet_Destroy(&wordCardSet);

	return 0;
}
#endif

/*
*	명칭 : IndexCardSet_Create
*	기능 : 색인카드집을 만든다.
*	출력 : 없음
*	입력 : 없음
*/
void IndexCardSet_Create(IndexCardSet* indexCardSet) {
	BinaryTree_Create(&indexCardSet->indexCards);
	indexCardSet->length = 0;
}

/*
*	명칭 : IndexCardSet_TakeIn
*	기능 : 색인카드집에서 끼운다.
*	출력 : 색인카드 링크
*	입력 : 단어카드 링크
*/
IndexCard* IndexCardSet_TakeIn(IndexCardSet* indexCardSet, WordCard* wordCardLink) {
	BinaryNode* node;
	IndexCard indexCard;
	IndexCard* indexCardLink;

	indexCard.index.alphabet = wordCardLink->word.spelling[0];
	if (indexCard.index.alphabet < 'a')
	{
		indexCard.index.alphabet = (char)(((Long)indexCard.index.alphabet) + 32);
	}

	node = Search(&indexCardSet->indexCards, &indexCard, CompareIndexCards);

	if (node == NULL)
	{
		IndexCard_Create(&indexCard, wordCardLink->word.spelling[0], 2);
		node = BinaryTree_Insert(&indexCardSet->indexCards, &indexCard, sizeof(IndexCard), CompareIndexCards);
		(indexCardSet->length)++;
	}

	indexCardLink = (IndexCard*)(node + 1);
	IndexCard_TakeIn(indexCardLink, wordCardLink);

	return indexCardLink;
}

/*
*	명칭 : IndexCardSet_TakeOut
*	기능 : 색인카드집에서 꺼낸다.
*	출력 : 색인카드링크
*	입력 : 알파벳, 단어카드 링크
*/
IndexCard* IndexCardSet_TakeOut(IndexCardSet* indexCardSet, char alphabet, WordCard* wordCardLink) {
	BinaryNode* node;
	IndexCard* indexCardLink;
	IndexCard indexCard;
	Long index;

	indexCard.index.alphabet = alphabet;
	if (indexCard.index.alphabet < 'a')
	{
		indexCard.index.alphabet = (char)(((Long)indexCard.index.alphabet) + 32);
	}

	node = Search(&indexCardSet->indexCards, &indexCard, CompareIndexCards);

	indexCardLink = (IndexCard*)(node + 1);

	index = IndexCard_Find(indexCardLink, wordCardLink);

	IndexCard_TakeOut(indexCardLink, index);

	if (indexCardLink->length <= 0)
	{
		indexCardLink = BinaryTree_Delete(&indexCardSet->indexCards, &indexCard, sizeof(IndexCard), CompareIndexCards);
		indexCardSet->length--;
	}

	return indexCardLink;
}

/*
*	명칭 : IndexCardSet_Find
*	기능 : 색인카드집을 찾는다.
*	출력 : 색인카드링크
*	입력 : 알파벳
*/
IndexCard* IndexCardSet_Find(IndexCardSet* indexCardSet, char alphabet) {
	BinaryNode* node;
	IndexCard* indexCardLink = NULL;
	IndexCard indexCard;

	indexCard.index.alphabet = alphabet;
	if (indexCard.index.alphabet < 'a')
	{
		indexCard.index.alphabet = (char)(((Long)indexCard.index.alphabet) + 32);
	}
	
	node = Search(&indexCardSet->indexCards, &indexCard, CompareIndexCards);

	if (node != NULL)
	{
		indexCardLink = (IndexCard*)(node + 1);
	}

	return indexCardLink;
}

/*
*	명칭 : IndexCardSet_Arrange
*	기능 : 색인카드집을 정리한다.
*	출력 : 없음
*	입력 : 없음
*/
void IndexCardSet_Arrange(IndexCardSet* indexCardSet) {
	Node_Arrange(indexCardSet->indexCards.root);
	MakeBalance(&indexCardSet->indexCards, sizeof(IndexCard));
}

/*
*	명칭 : Node_Arrange
*	기능 : 노드를 순회하며, 배열을 정리한다.
*	출력 : 없음
*	입력 : 없음
*/
void Node_Arrange(BinaryNode* node) {
	IndexCard* indexCardLink;

	if (node != NULL)
	{
		Node_Arrange(node->left);
		Node_Arrange(node->right);
		indexCardLink = (IndexCard*)(node + 1);
		IndexCard_Arrange(indexCardLink);
	}
}

/*
*	명칭 : MakeList
*	기능 : 색인카드목록을 만든다.
*	출력 : 색인카드들, 개수
*	입력 : 없음
*/
void MakeList(IndexCardSet* indexCardSet, IndexCard* (*indexCards), Long* count) {
	MakeKeys(&indexCardSet->indexCards, indexCards, count, sizeof(IndexCard));
}

/*
*	명칭 : IndexCardSet_TakeOutAll
*	기능 : 색인카드목록을 비운다.
*	출력 : 없음
*	입력 : 없음
*/
void IndexCardSet_TakeOutAll(IndexCardSet* indexCardSet) {
	Node_DestroyArray(indexCardSet->indexCards.root);
	BinaryTree_Destroy(&indexCardSet->indexCards);
	BinaryTree_Create(&indexCardSet->indexCards);
	indexCardSet->length = 0;
}

/*
*	명칭 : IndexCardSet_Destroy
*	기능 : 색인카드집을 지운다.
*	출력 : 없음
*	입력 : 없음
*/
void IndexCardSet_Destroy(IndexCardSet* indexCardSet) {
	Node_DestroyArray(indexCardSet->indexCards.root);
	BinaryTree_Destroy(&indexCardSet->indexCards);
}

/*
*	명칭 : Node_DestroyArray
*	기능 : 노드를 순회하며 배열을 지운다.
*	출력 : 없음
*	입력 : 없음
*/
void Node_DestroyArray(BinaryNode* node) {
	IndexCard* indexCardLink;

	if (node != NULL)
	{
		Node_DestroyArray(node->left);
		Node_DestroyArray(node->right);
		indexCardLink = (IndexCard*)(node + 1);
		IndexCard_Destroy(indexCardLink);
	}
}

/*
*	명칭 : CompareIndexCards
*	기능 : 색인까드끼리 비교한다.
*	출력 : 비교값
*	입력 : 하나, 다른
*/
int CompareIndexCards(void* one, void* other) {
	IndexCard* one_ = (IndexCard*)one;
	IndexCard* other_ = (IndexCard*)other;
	int ret;

	if (one_->index.alphabet > other_->index.alphabet)
	{
		ret = 1;
	}
	else if (one_->index.alphabet == other_->index.alphabet)
	{
		ret = 0;
	}
	else if (one_->index.alphabet < other_->index.alphabet)
	{
		ret = -1;
	}

	return ret;
}