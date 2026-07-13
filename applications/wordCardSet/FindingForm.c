#include "FindingForm.h"
#include "WordCardSet.h"
#include "resource.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <WinUser.h>

#pragma warning(disable:4996)

BOOL CALLBACK FindingFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
	case WM_INITDIALOG:
		ret = FindingForm_OnInitDialog(hWnd, wParam, lParam);
		break;
	case WM_COMMAND:
		ret = FindingForm_OnCommand(hWnd, wParam, lParam);
		break;
	case WM_CLOSE:
		ret = FindingForm_OnClose(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL FindingForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (LOWORD(wParam))
	{
	case IDC_RADIO_SPELLING:
		ret = FindingForm_OnSpellingRadioButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_RADIO_MEANING:
		ret = FindingForm_OnMeaningRadioButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_FIND:
		ret = FindingForm_OnFindButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_SELECT:
		ret = FindingForm_OnSelectButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_FIRST:
		ret = FindingForm_OnFirstButtonClicked(hWnd, wParam, lParam);
		break;	
	case IDC_BUTTON_PREVIOUS:
		ret = FindingForm_OnPreviousButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_NEXT:
		ret = FindingForm_OnNextButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_LAST:
		ret = FindingForm_OnLastButtonClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL FindingForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	//1.1 철자 라디오버튼에서 선택한다.
	SendMessage(GetDlgItem(hWnd, IDC_RADIO_SPELLING), BM_SETCHECK, (WPARAM)BST_CHECKED, 0);

	//1.2 뜻 에디트 컨트롤에서 비활성화한다.
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_MEANING), WM_ENABLE, FALSE, 0);

	return TRUE;
}

BOOL FindingForm_OnSpellingRadioButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED) //2. 철자 라디오버튼이 클릭되었을 때,
	{
		//2.1 뜻 에디트 컨트롤에서 공란으로 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_MEANING), WM_SETTEXT, 0, (LPARAM)"");

		//2.2 뜻 에디트 컨트롤에서 비활성화 한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_MEANING), WM_ENABLE, FALSE, 0);

		//2.3 철자 에디트 컨트롤에서 활성화 한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_SPELLING), WM_ENABLE, TRUE, 0);
	}

	return TRUE;
}

BOOL FindingForm_OnMeaningRadioButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED) //3. 뜻 라디오버튼이 클릭되었을 때,
	{
		//3.1 철자 에디트 컨트롤에서 공란으로 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_SPELLING), WM_SETTEXT, 0, (LPARAM)"");

		//3.2 철자 에디트 컨트롤에서 비활성화 한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_SPELLING), WM_ENABLE, FALSE, 0);

		//3.3 뜻 에디트 컨트롤에서 활성화 한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_MEANING), WM_ENABLE, TRUE, 0);
	}

	return TRUE;
}

BOOL FindingForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long spellingRadioButton;
	Long meaningRadioButton;
	TCHAR spelling[32];
	TCHAR meaning[32];
	HWND wordCardSetFormWindow;
	WordCardSet* wordCardSet;
	WordCard* (*indexes);
	Long count;
	Long index;
	
	if (HIWORD(wParam) == BN_CLICKED) //4.1 찾기 버튼을 클릭했을 때,
	{
		//4.1 라디오버튼과 에디트 컨트롤에서 조건을 읽는다.
		spellingRadioButton = SendMessage(GetDlgItem(hWnd, IDC_RADIO_SPELLING), BM_GETCHECK, 0, 0);
		meaningRadioButton = SendMessage(GetDlgItem(hWnd, IDC_RADIO_MEANING), BM_GETCHECK, 0, 0);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_SPELLING), WM_GETTEXT, (WPARAM)32, (LPARAM)spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_MEANING), WM_GETTEXT, (WPARAM)32, (LPARAM)meaning);

		//4.2 단어카드집 윈도우를 찾는다.
		wordCardSetFormWindow = FindWindow("#32770", "단어카드집");
		wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetFormWindow, GWLP_USERDATA);

		//4.3 철자 라디오버튼이 선택되었으면, 단어카드집 윈도우의 단어카드집에서 철자로 찾는다.
		indexes = (WordCard*(*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		if (indexes != NULL)
		{
			free(indexes);
			indexes = NULL;
		}

		if (spellingRadioButton == BST_CHECKED)
		{
			FindBySpelling(wordCardSet, spelling, &indexes, &count);
		}
		else if (meaningRadioButton == BST_CHECKED)
		{
			FindByMeaning(wordCardSet, meaning, &indexes, &count);
		}

		SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)indexes);
		SetProp(hWnd, "count", (HANDLE)count);

		//4.5 찾았으면,
		if (count > 0)
		{
			//4.5.1 검색결과의 첫번째 위치로 이동한다.
			index = 0;
			SetProp(hWnd, "index", (HANDLE)index);

			//4.5.2 단어카드 정적 컨트롤에서 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.spelling);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.wordClass);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.meaning);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.example);
		}
		else //4.6 찾지 못했다면,
		{
			//4.6.1 단어카드 정적 컨트롤에서 공란으로 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)"");
		}
	}

	return TRUE;
}

BOOL FindingForm_OnFirstButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	WordCard* (*indexes);

	if (HIWORD(wParam) == BN_CLICKED) //5. 처음 버튼이 클릭되었을 때,
	{
		//5.1 검색결과의 첫번째 위치로 이동한다.
		index = 0;
		SetProp(hWnd, "index", (HANDLE)index);

		//5.2 단어카드 정적 컨트롤에서 쓴다.
		indexes = (WordCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.example);
	}

	return TRUE;
}

BOOL FindingForm_OnPreviousButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	WordCard* (*indexes);

	if (HIWORD(wParam) == BN_CLICKED) //6. 이전 버튼이 클릭되었을 때,
	{
		//6.1 검색결과의 이전 위치로 이동한다.
		index = (Long)GetProp(hWnd, "index");
		index--;
		if (index < 0)
		{
			index = 0;
		}
		SetProp(hWnd, "index", (HANDLE)index);

		//6.2 단어카드 정적 컨트롤에서 쓴다.
		indexes = (WordCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.example);
	}

	return TRUE;
}

BOOL FindingForm_OnNextButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	Long count;
	WordCard* (*indexes);

	if (HIWORD(wParam) == BN_CLICKED) //7. 다음 버튼이 클릭되었을 때,
	{
		//7.1 검색결과의 다음 위치로 이동한다.
		index = (Long)GetProp(hWnd, "index");
		count = (Long)GetProp(hWnd, "count");
		index++;
		if (index >= count)
		{
			index = count-1;
		}
		SetProp(hWnd, "index", (HANDLE)index);

		//7.2 단어카드 정적 컨트롤에서 쓴다.
		indexes = (WordCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.example);
	}

	return TRUE;
}

BOOL FindingForm_OnLastButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	Long count;
	WordCard* (*indexes);

	if (HIWORD(wParam) == BN_CLICKED) //8. 처음 버튼이 클릭되었을 때,
	{
		//8.1 검색결과의 첫번째 위치로 이동한다.
		count = GetProp(hWnd, "count");
		index = count-1;
		SetProp(hWnd, "index", (HANDLE)index);

		//8.2 단어카드 정적 컨트롤에서 쓴다.
		indexes = (WordCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.example);
	}

	return TRUE;
}

BOOL FindingForm_OnSelectButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	WordCard* (*indexes);
	HWND wordCardSetFormWindow;
	WordCardSet* wordCardSet;
	WordCard* ret;

	if (HIWORD(wParam) == BN_CLICKED)
	{
		//9.1 검색결과의 현재위치를 읽는다.
		indexes = (WordCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = (Long)GetProp(hWnd, "index");

		//9.2 단어카드집 윈도우를 찾는다.
		wordCardSetFormWindow = FindWindow("#32770", "단어카드집");

		//9.3 단위카드집 윈도우의 단어카드집에서 현재위치를 옮긴다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetFormWindow, GWLP_USERDATA);
		ret = Move(wordCardSet, indexes[index]);

		//9.4 단어카드집 윈도우의 단어카드 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)ret->word.spelling);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)ret->word.wordClass);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)ret->word.meaning);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)ret->word.example);

		//9.5 윈도우를 닫는다.
		RemoveProp(hWnd, "index");
		RemoveProp(hWnd, "count");
		if (indexes != NULL)
		{
			free(indexes);
		}

		EndDialog(hWnd, 0);
	}

	return TRUE;
}

BOOL FindingForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCard* (*indexes);

	//10.1 윈도우를 닫는다.
	RemoveProp(hWnd, "index");
	RemoveProp(hWnd, "count");
	indexes = (WordCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
	if (indexes != NULL)
	{
		free(indexes);
	}

	EndDialog(hWnd, 0);

	return TRUE;
}