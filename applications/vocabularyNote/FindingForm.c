#include "FindingForm.h"
#include "VocabularyNote.h"
#include "resource.h"

#include <WinUser.h>
#include <CommCtrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma warning(disable:4996)

BOOL CALLBACK FindingFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
	case WM_INITDIALOG :
		ret = FINDINGFORM_OnInitDialog(hWnd, wParam, lParam);
		break;
	case WM_CLOSE:
		ret = FINDINGFORM_OnClose(hWnd, wParam, lParam);
		break;
	case WM_COMMAND:
		ret = FINDINGFORM_OnCommand(hWnd, wParam, lParam);
		break;
	case WM_NOTIFY:
		ret = FINDINGFORM_OnNotify(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL FINDINGFORM_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (LOWORD(wParam))
	{
	case IDC_RADIO_SPELLING :
		ret = FINDINGFORM_OnSpellingRadioButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_RADIO_MEANING:
		ret = FINDINGFORM_OnMeaningRadioButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_FINDINGFORM_FIND:
		ret = FINDINGFORM_OnFindButtonClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL FINDINGFORM_OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (((LPNMHDR)lParam)->idFrom)
	{
	case IDC_LIST_WORDS :
		ret = FINDINGFORM_OnListViewItemDoubleClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

//1. 윈도우가 생성되었을 때,
BOOL FINDINGFORM_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	LVCOLUMN column = { 0, };

	// 1.1 리스트뷰 컨트롤에서 헤더를 만든다.
	column.mask = LVCF_WIDTH | LVCF_TEXT;

	column.cx = 50;
	column.pszText = "번호";
	SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_INSERTCOLUMN, (WPARAM)0, (LPARAM)&column);

	column.cx = 100;
	column.pszText = "철자";
	SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_INSERTCOLUMN, (WPARAM)1, (LPARAM)&column);

	column.cx = 50;
	column.pszText = "품사";
	SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_INSERTCOLUMN, (WPARAM)2, (LPARAM)&column);

	column.cx = 100;
	column.pszText = "뜻";
	SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_INSERTCOLUMN, (WPARAM)3, (LPARAM)&column);

	column.cx = 200;
	column.pszText = "예문";
	SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_INSERTCOLUMN, (WPARAM)4, (LPARAM)&column);

	//1.2 리스트뷰 컨트롤의 확장스타일을 설정한다.
	SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETEXTENDEDLISTVIEWSTYLE, 0, LVS_EX_FULLROWSELECT);

	//1.3 철자 라디오 버튼을 선택한다.
	SendMessage(GetDlgItem(hWnd, IDC_RADIO_SPELLING), BM_SETCHECK, (WPARAM)BST_CHECKED, 0);

	//1.4 뜻 에디트 컨트롤을 비활성화한다.
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_ENABLE, FALSE, 0);

	return TRUE;
}

//2. 철자 라디오 버튼이 클릭되었을 때,
BOOL FINDINGFORM_OnSpellingRadioButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED)
	{
		//2.1 철자 에디트 컨트롤을 활성화 한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_ENABLE, TRUE, 0);

		//2.2 뜻 에디트 컨트롤에서 텍스트를 지운다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)"");

		//2.3 뜻 에디트 컨트롤을 비활성화한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_ENABLE, FALSE, 0);
	}

	return TRUE;
}

//3. 뜻 라디오 버튼이 클릭되었을 때,
BOOL FINDINGFORM_OnMeaningRadioButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED)
	{
		//3.1 뜻 에디트 컨트롤을 활성화 한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_ENABLE, TRUE, 0);

		//3.2 철자 에디트 컨트롤에서 텍스트를 지운다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)"");

		//3.3 철자 에디트 컨트롤을 비활성화한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_ENABLE, FALSE, 0);
	}

	return TRUE;
}

//4. 찾기 버튼이 클릭되었을 때,
BOOL FINDINGFORM_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR spelling[32];
	TCHAR meaning[32];
	HWND vocabularyNoteWindow;
	VocabularyNote* vocabularyNote;
	Long(*indexes);
	Long count;
	LVITEM item = { 0, };
	Long i = 0;
	TCHAR buffer[64];
	Long spellingRadioButton;
	Long meaningRadioButton;
	Word word;

	if (HIWORD(wParam) == BN_CLICKED)
	{
		//4.1 라디오 버튼을 읽는다.
		spellingRadioButton = SendMessage(GetDlgItem(hWnd, IDC_RADIO_SPELLING), BM_GETCHECK, 0, 0);
		meaningRadioButton = SendMessage(GetDlgItem(hWnd, IDC_RADIO_MEANING), BM_GETCHECK, 0, 0);

		//4.2 철자, 뜻을 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_GETTEXT, (WPARAM)32, (LPARAM)spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_GETTEXT, (WPARAM)32, (LPARAM)meaning);

		//4.3 단어장 윈도우를 찾는다.
		vocabularyNoteWindow = FindWindow("#32770", "단어장");

		//4.4 철자 라디오 버튼이 선택되었다면, 단어장에서 철자로 찾는다.
		vocabularyNote = (VocabularyNote*)GetWindowLongPtr(vocabularyNoteWindow, GWLP_USERDATA);
		indexes = (Long(*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		if (indexes != NULL)
		{
			free(indexes);
			indexes = NULL;
		}

		if (spellingRadioButton == BST_CHECKED)
		{
			FindBySpelling(vocabularyNote, spelling, &indexes, &count);
		}
		else if (meaningRadioButton == BST_CHECKED)
		{
			FindByMeaning(vocabularyNote, meaning, &indexes, &count);
		}

		SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)indexes);

		//4.6 리스트뷰 컨트롤에서 모든 항목을 지운다.
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_DELETEALLITEMS, 0, 0);

		//4.7 개수만큼 반복한다. 4.7.1 리스트뷰 컨트롤에서 항목을 추가한다.
		item.mask = LVIF_TEXT;
		while (i < count)
		{
			item.iItem = i;

			item.iSubItem = 0;
			sprintf(buffer, "%ld", i + 1);
			item.pszText = buffer;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_INSERTITEM, 0, (LPARAM)&item);


			item.iSubItem = 1;
			word = VocabularyNote_GetAt(vocabularyNote, indexes[i]);
			item.pszText = word.spelling;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

			item.iSubItem = 2;
			item.pszText = word.wordClass;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

			item.iSubItem = 3;
			item.pszText = word.meaning;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

			item.iSubItem = 4;
			item.pszText = word.example;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

			i++;
		}
	}

	return TRUE;
}

//5. 리스트뷰 컨트롤에서 항목이 더블클릭되었을 때,
BOOL FINDINGFORM_OnListViewItemDoubleClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	TCHAR spelling[32];
	TCHAR wordClass[8];
	TCHAR meaning[32];
	TCHAR example[32];
	LVITEM item = { 0, };
	HWND vocabularyNoteWindow;
	Long previousIndex;
	Long(*indexes);

	if (((LPNMHDR)lParam)->code == NM_DBLCLK)
	{
		//5.1 리스트뷰 컨트롤에서 위치를 읽는다.
		index = SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_GETSELECTIONMARK, 0, 0);

		//5.2 리스트뷰 컨트롤에서 항목을 읽는다.
		item.mask = LVIF_TEXT;
		item.iItem = index;

		item.iSubItem = 1;
		item.cchTextMax = 32;
		item.pszText = spelling;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_GETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 2;
		item.cchTextMax = 8;
		item.pszText = wordClass;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_GETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 3;
		item.cchTextMax = 32;
		item.pszText = meaning;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_GETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 4;
		item.cchTextMax = 256;
		item.pszText = example;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_GETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		//5.3 단어장 윈도우를 찾는다.
		vocabularyNoteWindow = FindWindow("#32770", "단어장");

		//5.4 단어장 윈도우의 리스트뷰 컨트롤에서 항목을 선택한다.
		SetFocus(GetDlgItem(vocabularyNoteWindow, IDC_LIST_WORDS));
		previousIndex = SendMessage(GetDlgItem(vocabularyNoteWindow, IDC_LIST_WORDS), LVM_GETSELECTIONMARK, 0, 0);
		
		item.mask = LVIF_STATE;
		item.stateMask = LVIS_FOCUSED | LVIS_SELECTED;
		if (previousIndex != -1)
		{
			item.iItem = previousIndex;
			item.state = 0;
			SendMessage(GetDlgItem(vocabularyNoteWindow, IDC_LIST_WORDS), LVM_SETITEMSTATE, (WPARAM)previousIndex, (LPARAM)&item);
			SendMessage(GetDlgItem(vocabularyNoteWindow, IDC_LIST_WORDS), LVM_SETSELECTIONMARK, 0, -1);
		}
		indexes = (Long(*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		item.iItem = indexes[index];
		item.state = LVIS_FOCUSED | LVIS_SELECTED;
		SendMessage(GetDlgItem(vocabularyNoteWindow, IDC_LIST_WORDS), LVM_SETITEMSTATE, (WPARAM)indexes[index], (LPARAM)&item);
		SendMessage(GetDlgItem(vocabularyNoteWindow, IDC_LIST_WORDS), LVM_SETSELECTIONMARK, 0, indexes[index]);

		//5.5 단어장 윈도우에서 철자, 품사, 뜻, 예문을 적는다.
		SendMessage(GetDlgItem(vocabularyNoteWindow, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)spelling);
		SendMessage(GetDlgItem(vocabularyNoteWindow, IDC_COMBO_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordClass);
		SendMessage(GetDlgItem(vocabularyNoteWindow, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)meaning);
		SendMessage(GetDlgItem(vocabularyNoteWindow, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)example);

		//5.6 찾기 윈도우를 닫는다.
		if (indexes != NULL)
		{
			free(indexes);
			indexes = NULL;
		}

		EndDialog(hWnd, 0);
	}

	return TRUE;
}

//6. 닫기 버튼이 클릭되었을 때,
BOOL FINDINGFORM_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long(*indexes);

	//6.1 찾기 윈도우를 닫는다.
	indexes = (Long(*))GetWindowLongPtr(hWnd, GWLP_USERDATA);

	if (indexes != NULL)
	{
		free(indexes);
		indexes = NULL;
	}

	EndDialog(hWnd, 0);

	return TRUE;
}
