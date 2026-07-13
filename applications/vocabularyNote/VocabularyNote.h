#ifndef _VOCABULARYNOTE_H
#define _VOCABULARYNOTE_H
#include "Array.h"

typedef struct _word {
	char spelling[32];
	char wordClass[8];
	char meaning[32];
	char example[256];
}Word;

typedef struct _vocabularyNote {
	Array words;
	Long capacity;
	Long length;
}VocabularyNote;

void VocabularyNote_Create(VocabularyNote* vocabularyNote, Long capacity);
Long Load(VocabularyNote* vocabularyNote);

Long Record(VocabularyNote* vocabularyNote, char(*spelling), char(*wordClass), char(*meaning), char(*example));
Word VocabularyNote_GetAt(VocabularyNote* vocabularyNote, Long index);
void FindBySpelling(VocabularyNote* vocabularyNote, char(*spelling), Long* (*indexes), Long* count);
void FindByMeaning(VocabularyNote* vocabularyNote, char(*meaning), Long* (*indexes), Long* count);
Long Correct(VocabularyNote *vocabularyNote, Long index, char (*meaning), char (*example));
Long Erase(VocabularyNote *vocabularyNote, Long index);
void Arrange(VocabularyNote *vocabalaryNote);

Long Save(VocabularyNote* vocabularyNote);
void VocabularyNote_Destroy(VocabularyNote* vocabularyNote);

int CompareSpellings(void* one, void* other);
int CompareMeanings(void* one, void* other);
int CompareWords(void* one, void* other);

#endif // !_VOCABULARYNOTE_H
