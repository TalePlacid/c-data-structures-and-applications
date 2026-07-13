#ifndef _VOCABULARYNOTEFORM_H
#define _VOCABULARYNOTEFORM_H
#include <windows.h>

BOOL CALLBACK VocabularyNoteFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

BOOL VocabularyNoteForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL VocabularyNoteForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL VocabularyNoteForm_OnRecordButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL VocabularyNoteForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL VocabularyNoteForm_OnCorrectButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL VocabularyNoteForm_OnEraseButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL VocabularyNoteForm_OnArrangeButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL VocabularyNoteForm_OnSpellingEditFocusKilled(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL VocabularyNoteForm_OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL VocabularyNoteForm_OnListViewItemDoubleClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL VocabularyNoteForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam);
#endif // !_VOCABULARYNOTEFORM_H
