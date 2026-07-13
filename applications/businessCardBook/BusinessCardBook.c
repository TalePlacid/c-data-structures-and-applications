#include "BusinessCardBook.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma warning(disable:4996)

#if 0
int main(int argc, char* argv[]) {
	BusinessCardBook businessCardBook;
	BusinessCard* index;
	BusinessCard businessCard1 = { {"홍길동", "주임", "01011111111", "hong@naver.com"},{"삼성", "서울시 중구 1", "021111111", "0211111111", "www.samsung.com"} };
	BusinessCard businessCard2 = { {"김길동", "대리", "01022222222", "kim@naver.com"},{"삼성", "서울시 중구 1", "021111111", "0211111111", "www.samsung.com"} };
	BusinessCard businessCard3 = { {"김길동", "과장", "01033333333", "gil@naver.com"},{"엘지", "대전시 동구 2", "0422222222", "04222222222", "www.lg.com"} };
	BusinessCard businessCard4 = { {"이길동", "차장", "01044444444", "lee@hanmail.net"},{"네이버", "대구시 남구 3", "0533333333", "05333333333", "www.naver.com"} };
	BusinessCard businessCard5 = { {"박길동", "부장", "01055555555", "park@naver.com"},{"네이버", "대구시 남구 3", "0533333333", "05333333333", "www.naver.com"} };
	BusinessCard* (*indexes);
	Long count;
	Long i = 0;
	BusinessCard* ret;
	BusinessCard businessCard;
	BusinessCard* previous = NULL;

	//0. BusinessCardBook_Create
	BusinessCardBook_Create(&businessCardBook);

	//1. Load
	count = Load(&businessCardBook);
	if (count > 0)
	{
		index = BusinessCardBook_First(&businessCardBook);
		while (index != previous)
		{
			printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n", index->personal.name, index->personal.position, index->personal.cellphoneNumber, index->personal.emailAddress, index->company.name, index->company.address, index->company.telephoneNumber, index->company.faxNumber, index->company.url);
			previous = index;
			index = BusinessCardBook_Next(&businessCardBook);
		}
		printf("\n");
	}
	printf("%ld개 적재되었습니다.\n\n", count);

	//2~6. TakeIn
	index = TakeIn(&businessCardBook, businessCard1);
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", index->personal.name, index->personal.position, index->personal.cellphoneNumber, index->personal.emailAddress, index->company.name, index->company.address, index->company.telephoneNumber, index->company.faxNumber, index->company.url);

	index = TakeIn(&businessCardBook, businessCard2);
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", index->personal.name, index->personal.position, index->personal.cellphoneNumber, index->personal.emailAddress, index->company.name, index->company.address, index->company.telephoneNumber, index->company.faxNumber, index->company.url);

	index = TakeIn(&businessCardBook, businessCard3);
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", index->personal.name, index->personal.position, index->personal.cellphoneNumber, index->personal.emailAddress, index->company.name, index->company.address, index->company.telephoneNumber, index->company.faxNumber, index->company.url);

	index = TakeIn(&businessCardBook, businessCard4);
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", index->personal.name, index->personal.position, index->personal.cellphoneNumber, index->personal.emailAddress, index->company.name, index->company.address, index->company.telephoneNumber, index->company.faxNumber, index->company.url);

	index = TakeIn(&businessCardBook, businessCard5);
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", index->personal.name, index->personal.position, index->personal.cellphoneNumber, index->personal.emailAddress, index->company.name, index->company.address, index->company.telephoneNumber, index->company.faxNumber, index->company.url);

	//7. Find
	Find(&businessCardBook, "김길동", &indexes, &count);
	while (i < count)
	{
		printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n", indexes[i]->personal.name, indexes[i]->personal.position, indexes[i]->personal.cellphoneNumber, indexes[i]->personal.emailAddress, indexes[i]->company.name, indexes[i]->company.address, indexes[i]->company.telephoneNumber, indexes[i]->company.faxNumber, indexes[i]->company.url);
		i++;
	}
	printf("\n");

	if (indexes != NULL)
	{
		free(indexes);
	}

	//8. FindByCompanyName
	index = FindByCompanyName(&businessCardBook, "네이버");
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", index->personal.name, index->personal.position, index->personal.cellphoneNumber, index->personal.emailAddress, index->company.name, index->company.address, index->company.telephoneNumber, index->company.faxNumber, index->company.url);

	//9. BusinessCardBook_Move
	ret = BusinessCardBook_Move(&businessCardBook, index);
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", ret->personal.name, ret->personal.position, ret->personal.cellphoneNumber, ret->personal.emailAddress, ret->company.name, ret->company.address, ret->company.telephoneNumber, ret->company.faxNumber, ret->company.url);

	//10. TakeOut First
	index = BusinessCardBook_First(&businessCardBook);
	businessCard = TakeOut(&businessCardBook, index);
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", businessCard.personal.name, businessCard.personal.position, businessCard.personal.cellphoneNumber, businessCard.personal.emailAddress, businessCard.company.name, businessCard.company.address, businessCard.company.telephoneNumber, businessCard.company.faxNumber, businessCard.company.url);

	//11. TakeOut Next
	index = BusinessCardBook_Next(&businessCardBook);
	businessCard = TakeOut(&businessCardBook, index);
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", businessCard.personal.name, businessCard.personal.position, businessCard.personal.cellphoneNumber, businessCard.personal.emailAddress, businessCard.company.name, businessCard.company.address, businessCard.company.telephoneNumber, businessCard.company.faxNumber, businessCard.company.url);

	//12. TakeOut Previous
	index = BusinessCardBook_Previous(&businessCardBook);
	businessCard = TakeOut(&businessCardBook, index);
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", businessCard.personal.name, businessCard.personal.position, businessCard.personal.cellphoneNumber, businessCard.personal.emailAddress, businessCard.company.name, businessCard.company.address, businessCard.company.telephoneNumber, businessCard.company.faxNumber, businessCard.company.url);

	//13. TakeOut Last
	index = BusinessCardBook_Last(&businessCardBook);
	businessCard = TakeOut(&businessCardBook, index);
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", businessCard.personal.name, businessCard.personal.position, businessCard.personal.cellphoneNumber, businessCard.personal.emailAddress, businessCard.company.name, businessCard.company.address, businessCard.company.telephoneNumber, businessCard.company.faxNumber, businessCard.company.url);

	//14. TakeIn Again
	index = TakeIn(&businessCardBook, businessCard);
	printf("%s, %s, %s, %s, %s, %s, %s, %s, %s\n\n", index->personal.name, index->personal.position, index->personal.cellphoneNumber, index->personal.emailAddress, index->company.name, index->company.address, index->company.telephoneNumber, index->company.faxNumber, index->company.url);

	//15. Save
	count = Save(&businessCardBook);
	printf("%ld개 저장되었습니다.\n\n", count);

	//16. BusinessCardBook_Destroy
	BusinessCardBook_Destroy(&businessCardBook);

	return 0;
}
#endif

/*
*	명칭 : BusinessCardBook_Create
*	기능 : 명함철을 만든다.
*	출력 : 없음
*	입력 : 없음
*/
void BusinessCardBook_Create(BusinessCardBook* businessCardBook) {
	Create(&businessCardBook->businessCards);
	businessCardBook->length = 0;
	businessCardBook->current = NULL;
}

/*
*	명칭 : Load
*	기능 : 적재한다.
*	출력 : 개수
*	입력 : 없음
*/
Long Load(BusinessCardBook* businessCardBook) {
	FILE* personalFile;
	FILE* companyFile;
	Long companyIndex;
	Long i;
	Node* node;
	size_t personalFlag;
	size_t companyFlag;
	BusinessCard businessCard;

	personalFile = fopen("Personals.dat", "rb");
	companyFile = fopen("Companys.dat", "rb");

	if (personalFile != NULL && companyFile != NULL)
	{
		fread(&companyIndex, sizeof(Long), 1, personalFile);
		personalFlag = fread(&businessCard.personal, sizeof(Personal), 1, personalFile);
		while (!feof(personalFile) && personalFlag != 0)
		{
			fseek(companyFile, 0, SEEK_SET);
			i = 1;
			companyFlag = fread(&businessCard.company, sizeof(Company), 1, companyFile);
			while (!feof(companyFile) && i < companyIndex && companyFlag != 0)
			{
				i++;
				companyFlag = fread(&businessCard.company, sizeof(Company), 1, companyFile);
			}

			node = AppendFromTail(&businessCardBook->businessCards, &businessCard, sizeof(BusinessCard));

			businessCardBook->length++;
			businessCardBook->current = (BusinessCard*)(node + 1);

			fread(&companyIndex, sizeof(Long), 1, personalFile);
			personalFlag = fread(&businessCard.personal, sizeof(Personal), 1, personalFile);
		}

		fclose(personalFile);
		fclose(companyFile);
	}

	return businessCardBook->length;
}

/*
*	명칭 : TakeIn
*	기능 : 명함을 끼운다.
*	출력 : 위치
*	입력 : 명함
*/
BusinessCard* TakeIn(BusinessCardBook* businessCardBook, BusinessCard businessCard) {
	Node* node;
	node = AppendFromTail(&businessCardBook->businessCards, &businessCard, sizeof(BusinessCard));
	businessCardBook->length++;
	businessCardBook->current = (BusinessCard*)(node + 1);

	return businessCardBook->current;
}

/*
*	명칭 : Find
*	기능 : 성명으로 찾는다.
*	출력 : 위치
*	입력 : 성명
*/
void Find(BusinessCardBook* businessCardBook, char(*name), BusinessCard** (*indexes), Long* count) {
	Long i = 0;
	Node* (*nodes);

	LinearSearchDuplicate(&businessCardBook->businessCards, name, &nodes, count, ComparePersonalNames);
	(*indexes) = (BusinessCard * (*))calloc(businessCardBook->length, sizeof(BusinessCard*));
	while (i < *count)
	{
		(*indexes)[i] = (BusinessCard*)(nodes[i] + 1);
		i++;
	}

	if (nodes != NULL)
	{
		free(nodes);
	}
}

/*
*	명칭 : FindByCompanyName
*	기능 : 상호로 찾는다.
*	출력 : 위치
*	입력 : 상호
*/
BusinessCard* FindByCompanyName(BusinessCardBook* businessCardBook, char(*name)){
	Node* node;
	BusinessCard* index = NULL;

	node = LinearSearchUnique(&businessCardBook->businessCards, name, CompareCompanyNames);
	if (node != NULL)
	{
		index = (BusinessCard*)(node + 1);
	}
	
	return index;
}

/*
*	명칭 : TakeOut
*	기능 : 명함을 꺼낸다.
*	출력 : 명함
*	입력 : 위치
*/
BusinessCard TakeOut(BusinessCardBook* businessCardBook, BusinessCard* index) {
	Node* node;
	BusinessCard businessCard;
	Node* next;
	Node* previous;

	node = LinearSearchUnique(&businessCardBook->businessCards, index, CompareIndexes);

	GetAt(&businessCardBook->businessCards, node, &businessCard, sizeof(BusinessCard));

	previous = node->previous;
	next = node->next;

	Delete(&businessCardBook->businessCards, node);
	businessCardBook->length--;
	if (next != node)
	{
		businessCardBook->current = (BusinessCard*)(next + 1);
	}
	else if (previous != node)
	{
		businessCardBook->current = (BusinessCard*)(previous + 1);
	}
	else
	{
		businessCardBook->current = NULL;
	}

	return businessCard;
}

/*
*	명칭 : BusinessCardBook_First
*	기능 : 처음 위치로 이동한다.
*	출력 : 위치
*	입력 : 없음
*/
BusinessCard* BusinessCardBook_First(BusinessCardBook* businessCardBook) {
	Node* node;

	node = First(&businessCardBook->businessCards);
	businessCardBook->current = (BusinessCard*)(node + 1);

	return businessCardBook->current;
}

/*
*	명칭 : BusinessCardBook_Next
*	기능 : 다음 위치로 이동한다.
*	출력 : 위치
*	입력 : 없음
*/
BusinessCard* BusinessCardBook_Next(BusinessCardBook* businessCardBook) {
	Node* node;

	node = Next(&businessCardBook->businessCards);
	businessCardBook->current = (BusinessCard*)(node + 1);

	return businessCardBook->current;
}

/*
*	명칭 : BusinessCardBook_Previous
*	기능 : 이전 위치로 이동한다.
*	출력 : 위치
*	입력 : 없음
*/
BusinessCard* BusinessCardBook_Previous(BusinessCardBook* businessCardBook) {
	Node* node;

	node = Previous(&businessCardBook->businessCards);
	businessCardBook->current = (BusinessCard*)(node + 1);

	return businessCardBook->current;
}

/*
*	명칭 : BusinessCardBook_Last
*	기능 : 마지막 위치로 이동한다.
*	출력 : 위치
*	입력 : 없음
*/
BusinessCard* BusinessCardBook_Last(BusinessCardBook* businessCardBook) {
	Node* node;

	node = Last(&businessCardBook->businessCards);
	businessCardBook->current = (BusinessCard*)(node + 1);

	return businessCardBook->current;
}

/*
*	명칭 : BusinessCardBook_Move
*	기능 : 위치로 이동한다.
*	출력 : 위치
*	입력 : 위치
*/
BusinessCard* BusinessCardBook_Move(BusinessCardBook* businessCardBook, BusinessCard* index) {
	Node* node;

	node = LinearSearchUnique(&businessCardBook->businessCards, index, CompareIndexes);
	node = Move(&businessCardBook->businessCards, node);
	businessCardBook->current = (BusinessCard*)(node + 1);

	return businessCardBook->current;
}

/*
*	명칭 : Save
*	기능 : 저장한다.
*	출력 : 개수
*	입력 : 없음
*/
Long Save(BusinessCardBook* businessCardBook) {
	Long companyIndex;
	BusinessCard businessCard;
	Node* node;
	Node* previous = NULL;
	FILE* personalFile;
	FILE* companyFile;
	size_t companyFlag;
	Company company;

	personalFile = fopen("Personals.dat", "wb");
	companyFile = fopen("Companys.dat", "wb+");

	if (personalFile != NULL && companyFile != NULL)
	{
		node = First(&businessCardBook->businessCards);
		while (node != previous)
		{
			GetAt(&businessCardBook->businessCards, node, &businessCard, sizeof(BusinessCard));
			fseek(companyFile, 0, SEEK_SET);
			companyIndex = 1;
			companyFlag = fread(&company, sizeof(Company), 1, companyFile);
			while (!feof(companyFile) && companyFlag != 0 && strcmp(company.name, businessCard.company.name) != 0)
			{
				companyIndex++;
				companyFlag = fread(&company, sizeof(Company), 1, companyFile);
			}

			if (companyFlag == 0)
			{
				fwrite(&businessCard.company, sizeof(Company), 1, companyFile);
			}

			fwrite(&companyIndex, sizeof(Long), 1, personalFile);
			fwrite(&businessCard.personal, sizeof(Personal), 1, personalFile);

			previous = node;
			node = Next(&businessCardBook->businessCards);
		}

		fclose(personalFile);
		fclose(companyFile);
	}

	return businessCardBook->length;
}

/*
*	명칭 : BusinessCardBook_Destroy
*	기능 : 명함철을 지운다.
*	출력 : 없음
*	입력 : 없음
*/
void BusinessCardBook_Destroy(BusinessCardBook* businessCardBook) {
	Destroy(&businessCardBook->businessCards);
}

/*
*	명칭 : ComparePersonalNames
*	기능 : 성명으로 비교한다.
*	출력 : 비교값
*	입력 : 명함 링크, 성명
*/
int ComparePersonalNames(void* one, void* other) {
	BusinessCard* one_ = (BusinessCard*)one;
	char(*other_) = (char(*))other;
	int ret;

	ret = strcmp(one_->personal.name, other_);

	return ret;
}

/*
*	명칭 : CompareCompanyNames
*	기능 : 상호로 비교한다.
*	출력 : 비교값
*	입력 : 명함 링크, 상호
*/
int CompareCompanyNames(void* one, void* other) {
	BusinessCard* one_ = (BusinessCard*)one;
	char(*other_) = (char(*))other;
	int ret;

	ret = strcmp(one_->company.name, other_);

	return ret;
}

/*
*	명칭 : CompareIndexes
*	기능 : 주소로 비교한다.
*	출력 : 비교값
*	입력 : 주소, 주소
*/
int CompareIndexes(void* one, void* other) {
	int ret;
	
	if (one == other)
	{
		ret = 0;
	}
	else
	{
		ret = 1;
	}

	return ret;
}