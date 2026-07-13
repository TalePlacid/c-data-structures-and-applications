#ifndef _ADDRESSBOOK_H
#define _ADDRESSBOOK_H
#include "Array.h"

typedef struct _personal {
	char name[16];
	char address[256];
	char telephoneNumber[16];
	char emailAddress[64];
}Personal;

typedef struct _addressBook {
	Array personals;
	Long capacity;
	Long length;
}AddressBook;


void AddressBook_Create(AddressBook* addressBook, Long capacity);
Long Load(AddressBook* addressBook);

Long Record(AddressBook* addressBook, char(*name), char(*address), char(*telephoneNumber), char(*emailAddress));
void Find(AddressBook* addressBook, char(*name), Long* (*indexes), Long* count);
Long Correct(AddressBook* addressBook, Long index, char(*address), char(*telephoneNumber), char(*emailAddress));
Long Erase(AddressBook* addressBook, Long index);
void Arrange(AddressBook* addressBook);

Long Save(AddressBook* addressBook);
void AddressBook_Destroy(AddressBook* addressBook);

Personal AddressBook_GetAt(AddressBook* addressBook, Long index);

int CompareNames(void* one, void* other);
int ComparePersonals(void* one, void* other);

#endif // !_ADDRESSBOOK_H
