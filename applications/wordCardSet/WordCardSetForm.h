#ifndef _WORDCARDSETFORM_H
#define _WORDCARDSETFORM_H
#include <Windows.h>

BOOL CALLBACK WordCardSetFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

BOOL WordCardSetForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL WordCardSetForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL WordCardSetForm_OnTakeInButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL WordCardSetForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL WordCardSetForm_OnTakeOutButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL WordCardSetForm_OnArrangeButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL WordCardSetForm_OnFirstButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL WordCardSetForm_OnPreviousButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL WordCardSetForm_OnNextButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL WordCardSetForm_OnLastButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL WordCardSetForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam);

#endif // !_WORDCARDSETFORM_H
