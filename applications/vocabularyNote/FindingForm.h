#ifndef _FINDINGFORM_H
#define _FINDINGFORM_H
#include <windows.h>

BOOL CALLBACK FindingFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

BOOL FINDINGFORM_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL FINDINGFORM_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL FINDINGFORM_OnSpellingRadioButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL FINDINGFORM_OnMeaningRadioButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL FINDINGFORM_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL FINDINGFORM_OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL FINDINGFORM_OnListViewItemDoubleClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL FINDINGFORM_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam);

#endif // !_FINDINGFORM_H
