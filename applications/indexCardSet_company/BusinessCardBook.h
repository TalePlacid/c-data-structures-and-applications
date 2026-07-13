#ifndef _BusinessCardBook_h
#define _BusinessCardBook_h
#include "LinkedList.h"

typedef	struct _personal {
	char name[16];
	char position[16];
	char cellphoneNumber[16];
	char emailAddress[64];
}Personal;

typedef struct _company {
	char name[32];
	char address[256];
	char telephoneNumber[16];
	char faxNumber[16];
	char url[64];
}Company;

typedef struct _businessCard {
	Personal personal;
	Company company;
}BusinessCard;

typedef struct _businessCardBook {
	LinkedList businessCards;
	Long length;
	BusinessCard* current;
}BusinessCardBook;

void BusinessCardBook_Create(BusinessCardBook *businessCardBook);
Long Load(BusinessCardBook* businessCardBook);

BusinessCard* TakeIn(BusinessCardBook* businessCardBook, BusinessCard businessCard);
void Find(BusinessCardBook* businessCardBook, char(*name), BusinessCard** (*indexes), Long* count);
BusinessCard* FindByCompanyName(BusinessCardBook* businessCardBook, char(*name));
BusinessCard TakeOut(BusinessCardBook* businessCardBook, BusinessCard* index);

BusinessCard* BusinessCardBook_First(BusinessCardBook* businessCardBook);
BusinessCard* BusinessCardBook_Previous(BusinessCardBook* businessCardBook);
BusinessCard* BusinessCardBook_Next(BusinessCardBook* businessCardBook);
BusinessCard* BusinessCardBook_Last(BusinessCardBook* businessCardBook);
BusinessCard* BusinessCardBook_Move(BusinessCardBook* businessCardBook, BusinessCard* index);

Long Save(BusinessCardBook* businessCardBook);
void BusinessCardBook_Destroy(BusinessCardBook* businessCardBook);

int ComparePersonalNames(void* one, void* other);
int CompareCompanyNames(void* one, void* other);
int CompareIndexes(void* one, void* other);

#endif // !_BusinessCardBook_h
