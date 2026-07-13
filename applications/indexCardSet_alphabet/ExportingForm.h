#ifndef _EXPORTINGFORM_H //°¡µå
#define _EXPORTINGFORM_H
#include <Windows.h>

BOOL CALLBACK ExportingFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

BOOL ExportingForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL ExportingForm_OnBrowseButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);
BOOL ExportingForm_OnExportButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam);

BOOL ExportingForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam);

#endif // !_EXPORTINGFORM_H
