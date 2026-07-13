#include "IndexCardSet.h"
#include "IndexCard.h"
#include "BusinessCardBook.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma warning(disable:4996)

int main(int argc, char* argv[]) {
	BusinessCardBook businessCardBook;
	IndexCardSet indexCardSet;
	BusinessCard businessCard1 = { {"홍길동", "주임", "01011111111", "hong@naver.com"},{"삼성", "서울시 중구 1", "021111111", "0211111111", "www.samsung.com"} };
	BusinessCard businessCard2 = { {"김길동", "대리", "01022222222", "kim@naver.com"},{"삼성", "서울시 중구 1", "021111111", "0211111111", "www.samsung.com"} };
	BusinessCard businessCard3 = { {"김길동", "과장", "01033333333", "gil@naver.com"},{"엘지", "대전시 동구 2", "0422222222", "04222222222", "www.lg.com"} };
	BusinessCard businessCard4 = { {"이길동", "차장", "01044444444", "lee@hanmail.net"},{"네이버", "대구시 남구 3", "0533333333", "05333333333", "www.naver.com"} };
	BusinessCard businessCard5 = { {"박길동", "부장", "01055555555", "park@naver.com"},{"네이버", "대구시 남구 3", "0533333333", "05333333333", "www.naver.com"} };
	BusinessCard* businessCardLink;
	IndexCard* indexCardLink;
	Long i = 0;
	BusinessCard* (*businessCards);
	Long count;
	IndexCard(*indexCards);
	Long j;
	BusinessCard businessCard;

	//0. Create businessCardBook
	BusinessCardBook_Create(&businessCardBook);

	//1. Create indexCardSet
	IndexCardSet_Create(&indexCardSet);

	//2~11. TakeIn BusinessCards & indexCards
	businessCardLink = TakeIn(&businessCardBook, businessCard1);
	printf("2. %s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
	indexCardLink = IndexCardSet_TakeIn(&indexCardSet, businessCardLink);
	printf("3.\n");
	while (i < indexCardLink->length)
	{
		businessCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
		i++;
	}
	printf("\n");

	businessCardLink = TakeIn(&businessCardBook, businessCard2);
	printf("4. %s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
	indexCardLink = IndexCardSet_TakeIn(&indexCardSet, businessCardLink);
	printf("5.\n");
	i = 0;
	while (i < indexCardLink->length)
	{
		businessCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
		i++;
	}
	printf("\n");

	businessCardLink = TakeIn(&businessCardBook, businessCard3);
	printf("6. %s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
	indexCardLink = IndexCardSet_TakeIn(&indexCardSet, businessCardLink);
	printf("7.\n");
	i = 0;
	while (i < indexCardLink->length)
	{
		businessCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
		i++;
	}
	printf("\n");

	businessCardLink = TakeIn(&businessCardBook, businessCard4);
	printf("8. %s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
	indexCardLink = IndexCardSet_TakeIn(&indexCardSet, businessCardLink);
	printf("9.\n");
	i = 0;
	while (i < indexCardLink->length)
	{
		businessCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
		i++;
	}
	printf("\n");

	businessCardLink = TakeIn(&businessCardBook, businessCard5);
	printf("10. %s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
	indexCardLink = IndexCardSet_TakeIn(&indexCardSet, businessCardLink);
	printf("11.\n");
	i = 0;
	while (i < indexCardLink->length)
	{
		businessCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
		i++;
	}
	printf("\n");

	//12. Find indexCard
	indexCardLink = IndexCardSet_Find(&indexCardSet, "네이버");
	printf("12.\n");
	i = 0;
	while (i < indexCardLink->length)
	{
		businessCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
		i++;
	}
	printf("\n");

	//13. Find businessCards by personal name
	Find(&businessCardBook, "김길동", &businessCards, &count);

	printf("13.\n");
	i = 0;
	while (i < count)
	{
		printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCards[i]->personal.name, businessCards[i]->personal.position, businessCards[i]->personal.cellphoneNumber, businessCards[i]->personal.emailAddress, businessCards[i]->company.name, businessCards[i]->company.address, businessCards[i]->company.telephoneNumber, businessCards[i]->company.faxNumber, businessCards[i]->company.url);
		i++;
	}
	printf("\n");
	if (businessCards != NULL)
	{
		free(businessCards);
	}

	//14. Find businessCard by company name
	businessCardLink = FindByCompanyName(&businessCardBook, "네이버");
	printf("14. %s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);

	//15. Move
	businessCardLink = BusinessCardBook_Move(&businessCardBook, businessCardLink);
	printf("15. %s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);

	//16. Arrange indexCardSet
	IndexCardSet_Arrange(&indexCardSet);
	MakeList(&indexCardSet, &indexCards, &count);

	printf("16.\n");
	i = 0;
	while (i < count)
	{
		printf("(%ld) %s\n", i + 1, indexCards[i].name);
		j = 0;
		while (j < indexCards[i].length)
		{
			businessCardLink = IndexCard_GetAt(indexCards + i, j);
			printf("%ld) %s, %s, %s, %s, %s, %s, %s, %s, %s\n", j+1, businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
			j++;
		}
		printf("\n");
		i++;
	}

	if (indexCards != NULL)
	{
		free(indexCards);
	}

	//17. TakeOut First
	businessCardLink = BusinessCardBook_First(&businessCardBook);
	businessCard = TakeOut(&businessCardBook, businessCardLink);
	printf("17. %s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCard.personal.name, businessCard.personal.position, businessCard.personal.cellphoneNumber, businessCard.personal.emailAddress, businessCard.company.name, businessCard.company.address, businessCard.company.telephoneNumber, businessCard.company.faxNumber, businessCard.company.url);

	//18. TakeOut indexCard
	indexCardLink = IndexCardSet_TakeOut(&indexCardSet, businessCard.company.name, businessCardLink);
	printf("18. %s, %ld\n\n", indexCardLink->name, indexCardLink->length);

	//19. TakeOut Next
	businessCardLink = BusinessCardBook_Next(&businessCardBook);
	businessCard = TakeOut(&businessCardBook, businessCardLink);
	printf("19. %s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCard.personal.name, businessCard.personal.position, businessCard.personal.cellphoneNumber, businessCard.personal.emailAddress, businessCard.company.name, businessCard.company.address, businessCard.company.telephoneNumber, businessCard.company.faxNumber, businessCard.company.url);

	//20. TakeOut indexCard
	indexCardLink = IndexCardSet_TakeOut(&indexCardSet, businessCard.company.name, businessCardLink);
	if (indexCardLink == NULL)
	{
		printf("20. 지워졌습니다.\n\n");
	}

	//21. TakeOut Previous
	businessCardLink = BusinessCardBook_Previous(&businessCardBook);
	businessCard = TakeOut(&businessCardBook, businessCardLink);
	printf("21. %s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCard.personal.name, businessCard.personal.position, businessCard.personal.cellphoneNumber, businessCard.personal.emailAddress, businessCard.company.name, businessCard.company.address, businessCard.company.telephoneNumber, businessCard.company.faxNumber, businessCard.company.url);

	//22. TakeOut indexCard
	indexCardLink = IndexCardSet_TakeOut(&indexCardSet, businessCard.company.name, businessCardLink);
	if (indexCardLink == NULL)
	{
		printf("22. 지워졌습니다.\n\n");
	}

	//23. TakeOut Last
	businessCardLink = BusinessCardBook_Last(&businessCardBook);
	businessCard = TakeOut(&businessCardBook, businessCardLink);
	printf("23. %s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCard.personal.name, businessCard.personal.position, businessCard.personal.cellphoneNumber, businessCard.personal.emailAddress, businessCard.company.name, businessCard.company.address, businessCard.company.telephoneNumber, businessCard.company.faxNumber, businessCard.company.url);

	//24. TakeOut indexCard
	indexCardLink = IndexCardSet_TakeOut(&indexCardSet, businessCard.company.name, businessCardLink);
	printf("24. %s, %ld\n\n", indexCardLink->name, indexCardLink->length);

	//25. TakeIn again
	businessCardLink = TakeIn(&businessCardBook, businessCard);
	printf("25. %s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);

	//26. TakeIn indexCard
	indexCardLink = IndexCardSet_TakeIn(&indexCardSet, businessCardLink);
	printf("26.\n");
	i = 0;
	while (i < indexCardLink->length)
	{
		businessCardLink = IndexCard_GetAt(indexCardLink, i);
		printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n", businessCardLink->personal.name, businessCardLink->personal.position, businessCardLink->personal.cellphoneNumber, businessCardLink->personal.emailAddress, businessCardLink->company.name, businessCardLink->company.address, businessCardLink->company.telephoneNumber, businessCardLink->company.faxNumber, businessCardLink->company.url);
		i++;
	}
	printf("\n");

	//27. Destroy businessCardbook
	BusinessCardBook_Destroy(&businessCardBook);

	//28. Destroy indexCardSet
	IndexCardSet_Destroy(&indexCardSet);

	return 0;
}

/*
	명칭 : IndexCardSet_Create
	기능 : 색인카드집을 만든다.
	출력 : 없음
	입력 : 없음
*/
void IndexCardSet_Create(IndexCardSet* indexCardSet) {
	BinaryTree_Create(&indexCardSet->indexCards);
	indexCardSet->length = 0;
}

/*
	명칭 : IndexCardSet_TakeIn
	기능 : 색인카드를 끼운다.
	출력 : 색인카드 링크
	입력 : 명함 링크
*/
IndexCard* IndexCardSet_TakeIn(IndexCardSet* indexCardSet, BusinessCard* businessCardLink) {
	IndexCard* indexCardLink;
	BinaryNode* node;
	IndexCard indexCard;

	strcpy(indexCard.name, businessCardLink->company.name);
	node = Search(&indexCardSet->indexCards, &indexCard, CompareIndexCards);

	if (node == NULL)
	{
		IndexCard_Create(&indexCard, businessCardLink->company.name, 4);
		node = BinaryTree_Insert(&indexCardSet->indexCards, &indexCard, sizeof(IndexCard), CompareIndexCards);
		indexCardSet->length++;
	}

	indexCardLink = (IndexCard*)(node + 1);
	IndexCard_TakeIn(indexCardLink, businessCardLink);

	return indexCardLink;
}

/*
	명칭 : IndexCardSet_TakeOut
	기능 : 색인카드를 꺼낸다.
	출력 : 색인카드 링크
	입력 : 상호, 명함 링크
*/
IndexCard* IndexCardSet_TakeOut(IndexCardSet* indexCardSet, char(*name), BusinessCard* businessCardLink) {
	BinaryNode* node;
	IndexCard indexCard;
	Long index;
	IndexCard* indexCardLink;

	strcpy(indexCard.name, name);
	node = Search(&indexCardSet->indexCards, &indexCard, CompareIndexCards);
	indexCardLink = (IndexCard*)(node + 1);

	index = IndexCard_Find(indexCardLink, businessCardLink);
	
	IndexCard_TakeOut(indexCardLink, index);
	if (indexCardLink->length == 0)
	{
		IndexCard_Destroy(indexCardLink);
		node = BinaryTree_Delete(&indexCardSet->indexCards, indexCardLink, sizeof(IndexCard), CompareIndexCards);
		if (node == NULL)
		{
			indexCardLink = NULL;
		}
		indexCardSet->length--;
	}

	return indexCardLink;
}

/*
	명칭 : IndexCardSet_Find
	기능 : 상호로 색인카드를 찾는다.
	출력 : 색인카드 링크
	입력 : 상호
*/
IndexCard* IndexCardSet_Find(IndexCardSet* indexCardSet, char(*name)) {
	BinaryNode* node;
	IndexCard* indexCardLink = NULL;
	IndexCard indexCard;

	strcpy(indexCard.name, name);
	node = Search(&indexCardSet->indexCards, &indexCard, CompareIndexCards);

	if (node != NULL)
	{
		indexCardLink = (IndexCard*)(node + 1);
	}

	return indexCardLink;
}

/*
	명칭 : IndexCardSet_Arrange
	기능 : 색인카드집을 정리한다.
	출력 : 없음
	입력 : 없음
*/
void IndexCardSet_Arrange(IndexCardSet* indexCardSet) {
	Node_Arrange(indexCardSet->indexCards.root);
	MakeBalance(&indexCardSet->indexCards, sizeof(IndexCard));
}

/*
	명칭 : Node_Arrange
	기능 : 노드를 순회하며 명람링크 배열을 정리한다.
	출력 : 없음
	입력 : 없음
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
	명칭 : MakeList
	기능 : 색인카드목록을 만든다.
	출력 : 색인카드들, 개수
	입력 : 없음
*/
void MakeList(IndexCardSet* indexCardSet, IndexCard* (*indexCards), Long* count) {
	MakeKeys(&indexCardSet->indexCards, indexCards, count, sizeof(IndexCard));
}

/*
	명칭 : IndexCardSet_Destroy
	기능 : 색인카드집을 지운다.
	출력 : 없음
	입력 : 없음
*/
void IndexCardSet_Destroy(IndexCardSet* indexCardSet) {
	Node_DestroyArray(indexCardSet->indexCards.root);
	BinaryTree_Destroy(&indexCardSet->indexCards);
}

/*
	명칭 : Node_DestroyArray
	기능 : 노드를 순회하며 배열을 지운다.
	출력 : 없음
	입력 : 없음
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
	명칭 : CompareIndexCards
	기능 : 상호로 색인카드들을 비교한다.
	출력 : 반환값
	입력 : 하나, 다른
*/
int CompareIndexCards(void* one, void* other) {
	IndexCard* one_ = (IndexCard*)one;
	IndexCard* other_ = (IndexCard*)other;

	return strcmp(one_->name, other_->name);
}