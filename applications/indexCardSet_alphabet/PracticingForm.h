#ifndef _PRACTICINGFORM_H //guard
#define _PRACTICINGFORM_H
#include <Windows.h>

BOOL CALLBACK PracticingFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

BOOL PracticingForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL PracticingForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL PracticingForm_OnSubmitButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL PracticingForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam);

#endif // !_PRACTICINGFORM_H
