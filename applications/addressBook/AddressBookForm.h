#ifndef _ADDRESSBOOKFROM_H //guard
#define _ADDRESSBOOKFROM_H

#include <windows.h>

BOOL CALLBACK AddressBookFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

BOOL AddressBookForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL AddressBookForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL AddressBookForm_OnRecordButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL AddressBookForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL AddressBookForm_OnCorrectButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL AddressBookForm_OnEraseButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL AddressBookForm_OnArrangeButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL AddressBookForm_OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL AddressBookForm_OnListViewItemDoubleClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL AddressBookForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam);

#endif // _ADDRESSBOOKFROM_H
