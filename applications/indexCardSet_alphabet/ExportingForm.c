#include "ExportingForm.h"
#include "WordCardSet.h"
#include "resource.h"

#include <stdio.h>
#include <WinUser.h>
#include <shlobj_core.h>

#pragma warning(disable:4996)

BOOL CALLBACK ExportingFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
	case WM_COMMAND:
		ret = ExportingForm_OnCommand(hWnd, wParam, lParam);
		break;
	case WM_CLOSE:
		ret = ExportingForm_OnClose(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL ExportingForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (LOWORD(wParam))
	{
	case IDC_BUTTON_BROWSE:
		ret = ExportingForm_OnBrowseButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_EXPORT:
		ret = ExportingForm_OnExportButtonClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL ExportingForm_OnBrowseButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BROWSEINFO browseInfo = { 0, };
	TCHAR path[256];
	TCHAR folderName[64];
	LPBROWSEINFO browsePath;

	if (HIWORD(wParam) == BN_CLICKED) //1. 찾아보기 버튼을 클릭했을 때,
	{
		//1.1 폴더 탐색 대화상자를 출력한다.
		browseInfo.hwndOwner = hWnd;
		browseInfo.pidlRoot = NULL; // 바탕화면시작.
		browseInfo.pszDisplayName = folderName;
		browseInfo.lpszTitle = "저장할 폴더를 선택하세요";
		browseInfo.ulFlags = BIF_RETURNONLYFSDIRS;
		browsePath = SHBrowseForFolder(&browseInfo);

		//1.2 폴더를 선택했다면,
		if (browsePath != NULL)
		{
			SHGetPathFromIDList(browsePath, path); //경로추출
			CoTaskMemFree(browsePath); //할당해제

			//1.2.1 경로를 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_PATH), WM_SETTEXT, 0, (LPARAM)path);
		}
		else //1.3 폴더를 선택하지 않았다면,
		{
			//1.3.1 경로를 공란으로 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_PATH), WM_SETTEXT, 0, (LPARAM)"");
		}
	}
	return TRUE;
}

BOOL ExportingForm_OnExportButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR name[64];
	TCHAR path[256];
	HWND wordCardSetWindow;
	WordCardSet* wordCardSet;

	if (HIWORD(wParam) == BN_CLICKED) //2. 내보내기 버튼을 클릭했을 때,
	{
		//2.1 파일명을 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_NAME), WM_GETTEXT, (WPARAM)64, (LPARAM)name);

		//2.2 경로를 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PATH), WM_GETTEXT, (WPARAM)256, (LPARAM)path);

		//2.3 단어카드 윈도우를 찾는다.
		wordCardSetWindow = FindWindow("#32770", "단어카드집");

		//2.4  단어카드집 윈도우의 단어카드집에서 내보낸다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetWindow, GWLP_USERDATA);
		Export(wordCardSet, path, name);

		//2.5 윈도우를 닫는다.
		EndDialog(hWnd, 0);
	}
	return TRUE;
}

BOOL ExportingForm_OnClose(HWND hWnd, WPARAM wPAram, LPARAM lParam) {
	EndDialog(hWnd, 0);

	return TRUE;
}