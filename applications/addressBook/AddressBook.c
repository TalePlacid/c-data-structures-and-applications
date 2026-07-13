//AddressBook.c
/*
*	명칭 : AddressBook.c
*	기능 : 주소록 만들기, 기재하기, 찾기, 고치기, 지우기, 정리하기, 부수기
*	작성자 : 임재연
*	작성일 : 24-07-19
*/
#include "AddressBook.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma warning(disable:4996)

#if 0
int main(int argc, char argv[]){
	AddressBook addressBook;
	Long index;
	Personal ret;
	Long(*indexes);
	Long count;
	Long i = 0;

	//0. AddressBook_Create
	AddressBook_Create(&addressBook, 3);
	printf("%ld, %ld\n\n", addressBook.capacity, addressBook.length);

	//1. Load
	count = Load(&addressBook);
	while (i < count)
	{
		ret = AddressBook_GetAt(&addressBook, i);
		printf("%ld, %s, %s, %s, %s\n", i + 1, ret.name, ret.address, ret.telephoneNumber, ret.emailAddress);
		i++;
	}
	printf("\n");

	//2~5. Record
	index = Record(&addressBook, "홍길동", "서울시 중구 1", "021111111", "hong@gmail.com");
	ret = AddressBook_GetAt(&addressBook, index);
	printf("%ld, %s, %s, %s, %s\n", index + 1, ret.name, ret.address, ret.telephoneNumber, ret.emailAddress);

	index = Record(&addressBook, "김길동", "대전시 동구 2", "0422222222", "kim@naver.com");
	ret = AddressBook_GetAt(&addressBook, index);
	printf("%ld, %s, %s, %s, %s\n", index + 1, ret.name, ret.address, ret.telephoneNumber, ret.emailAddress);

	index = Record(&addressBook, "홍길동", "대구시 남구 3", "0533333333", "gil@naver.com");
	ret = AddressBook_GetAt(&addressBook, index);
	printf("%ld, %s, %s, %s, %s\n", index + 1, ret.name, ret.address, ret.telephoneNumber, ret.emailAddress);

	index = Record(&addressBook, "이길동", "부산시 서구 4", "0514444444", "lee@naver.com");
	ret = AddressBook_GetAt(&addressBook, index);
	printf("%ld, %s, %s, %s, %s\n\n", index + 1, ret.name, ret.address, ret.telephoneNumber, ret.emailAddress);

	//6. Find
	Find(&addressBook, "홍길동", &indexes, &count);
	i = 0;
	while (i < count)
	{
		ret = AddressBook_GetAt(&addressBook, indexes[i]);
		printf("%ld, %s, %s, %s, %s\n", indexes[i] + 1, ret.name, ret.address, ret.telephoneNumber, ret.emailAddress);
		i++;
	}
	printf("\n");
	if (indexes != NULL)
	{
		free(indexes);
	}

	//7. Correct
	index = Correct(&addressBook, 2, "청주시 상당구 9", "0439999999", "dong@naver.com");
	ret = AddressBook_GetAt(&addressBook, index);
	printf("%ld, %s, %s, %s, %s\n\n", index + 1, ret.name, ret.address, ret.telephoneNumber, ret.emailAddress);

	//8. Erase
	index = Erase(&addressBook, 1);
	if (index == -1)
	{
		printf("지워졌습니다\n\n");
	}

	//9.Arrange
	Arrange(&addressBook);
	i = 0;
	while (i < addressBook.length)
	{
		ret = AddressBook_GetAt(&addressBook, i);
		printf("%ld, %s, %s, %s, %s\n", i + 1, ret.name, ret.address, ret.telephoneNumber, ret.emailAddress);
		i++;
	}
	printf("\n");

	//10. Save
	count = Save(&addressBook);
	printf("%ld개 저장되었습니다.\n\n", count);

	//11. AddressBook_Destroy
	AddressBook_Destroy(&addressBook);

	return 0;
}
#endif
/*
*	명칭 : AddressBook_Create
*	기능 : 주소록을 힙에 할당한다.
*	출력 : 없음
*	입력 : 할당량
*/
void AddressBook_Create(AddressBook* addressBook, Long capacity) {
	Create(&addressBook->personals, capacity, sizeof(Personal));
	addressBook->capacity = capacity;
	addressBook->length = 0;
}

/*
*	명칭 : AddressBook_Destroy
*	기능 : 주소록을 힙에서 할당해제한다.
*	출력 : 없음
*	입력 : 없음
*/
void AddressBook_Destroy(AddressBook* addressBook) {
	Destroy(&addressBook->personals);
}

/*
*	명칭 : AddressBook_GetAt
*	기능 : 개인을 추출한다.
*	출력 : 개인
*	입력 : 위치
*/
Personal AddressBook_GetAt(AddressBook* addressBook, Long index) {
	Personal personal;

	GetAt(&addressBook->personals, index, &personal, sizeof(Personal));

	return personal;
}

/*
*	명칭 : Record
*	기능 : 기재한다.
*	출력 : 위치
*	입력 : 성명, 주소, 전화번호, 이메일주소
*/
Long Record(AddressBook* addressBook, char(*name), char(*address), char(*telephoneNumber), char(*emailAddress)) {
	Personal personal;
	Long index;

	strcpy(personal.name, name);
	strcpy(personal.address, address);
	strcpy(personal.telephoneNumber, telephoneNumber);
	strcpy(personal.emailAddress, emailAddress);

	if (addressBook->length < addressBook->capacity)
	{
		index = Store(&addressBook->personals, addressBook->length, &personal, sizeof(Personal));
	}
	else
	{
		index = AppendFromRear(&addressBook->personals, &personal, sizeof(Personal));
		addressBook->capacity++;
	}
	addressBook->length++;

	return index;
}

/*
*	명칭 : CompareNames
*	기능 : 성명으로 비교한다.
*	출력 : 반환값
*	입력 : 하나, 다른
*/
int CompareNames(void* one, void* other) {
	Personal* one_ = (Personal*)one;
	char(*other_) = (char(*))other;

	return strcmp(one_->name, other_);
}

/*
*	명칭 : Find
*	기능 : 찾는다.
*	출력 : 위치들, 개수
*	입력 : 성명
*/
void Find(AddressBook* addressBook, char(*name), Long* (*indexes), Long* count) {
	LinearSearchDuplicate(&addressBook->personals, name, indexes, count, sizeof(Personal), CompareNames);
}

/*
*	명칭 : Correct
*	기능 : 고친다.
*	출력 : 위치
*	입력 : 위치, 주소, 전화번호, 이메일주소
*/
Long Correct(AddressBook* addressBook, Long index, char(*address), char(*telephoneNumber), char(*emailAddress)) {
	Personal personal;

	GetAt(&addressBook->personals, index, &personal, sizeof(Personal));

	strcpy(personal.address, address);
	strcpy(personal.telephoneNumber, telephoneNumber);
	strcpy(personal.emailAddress, emailAddress);

	index = Modify(&addressBook->personals, index, &personal, sizeof(Personal));

	return index;
}

/*
*	명칭 : Erase
*	기능 : 지운다.
*	출력 : 위치
*	입력 : 위치
*/
Long Erase(AddressBook* addressBook, Long index) {
	index = Delete(&addressBook->personals, index, sizeof(Personal));
	addressBook->capacity--;
	addressBook->length--;

	return index;
}

/*
*	명칭 : ComparePersonals
*	기능 : 개인들끼리 성명으로 비교한다.
*	출력 : 반환값
*	입력 : 하나, 다른
*/
int ComparePersonals(void* one, void* other) {
	Personal* one_ = (Personal*)one;
	Personal* other_ = (Personal*)other;

	return strcmp(one_->name, other_->name);
}

/*
*	명칭 : Arrange
*	기능 : 정리한다.
*	출력 : 없음
*	입력 : 없음
*/
void Arrange(AddressBook* addressBook) {
	InsertSort(&addressBook->personals, sizeof(Personal), ComparePersonals);
}

/*
*	명칭 : Save
*	기능 : 저장한다.
*	출력 : 개수
*	입력 : 없음
*/
Long Save(AddressBook* addressBook) {
	Long i = 0;
	Personal personal;
	FILE* file;

	file = fopen("Personals.dat", "wb");
	if (file != NULL)
	{
		while (i < addressBook->length)
		{
			GetAt(&addressBook->personals, i, &personal, sizeof(Personal));
			fwrite(&personal, sizeof(Personal), 1, file);
			i++;
		}
		fclose(file);
	}

	return addressBook->length;
}


/*
*	명칭 : Load
*	기능 : 적재한다.
*	출력 : 개수
*	입력 : 없음
*/
Long Load(AddressBook* addressBook) {
	Personal personal;
	FILE* file;
	size_t flag;

	file = fopen("Personals.dat", "rb");
	if (file != NULL)
	{
		flag = fread(&personal, sizeof(Personal), 1, file);
		while (!feof(file) && flag != 0)
		{
			if (addressBook->length < addressBook->capacity)
			{
				Store(&addressBook->personals, addressBook->length, &personal, sizeof(Personal));
			}
			else
			{
				AppendFromRear(&addressBook->personals, &personal, sizeof(Personal));
				addressBook->capacity++;
			}
			addressBook->length++;
			flag = fread(&personal, sizeof(Personal), 1, file);
		}
		fclose(file);
	}

	return addressBook->length;
}
