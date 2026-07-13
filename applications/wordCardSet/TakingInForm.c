#include "TakingInForm.h"
#include "WordCardSet.h"
#include "resource.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <WinUser.h>

#pragma warning(disable:4996)

BOOL CALLBACK TakingInFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
	case WM_INITDIALOG:
		ret = TakingInForm_OnInitDialog(hWnd, wParam, lParam);
		break;
	case WM_COMMAND:
		ret = TakingInForm_OnCommand(hWnd, wParam, lParam);
		break;
	case WM_CLOSE:
		ret = TakingInForm_OnClose(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}


BOOL TakingInForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	char wordClasses[][8] = { "명사", "대명사", "동사" , "부사" , "형용사" , "전치사" , "접속사" , "감탄사" };
	Long i;

	//1.1 품사 콤보박스 컨트롤에서 품사 항목들을 추가한다.
	for ( i = 0; i < sizeof(wordClasses) / sizeof(wordClasses[0]); i++)
	{
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_WORDCLASS), CB_ADDSTRING, 0, (LPARAM)wordClasses[i]);
	}

	return TRUE;
}

BOOL TakingInForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	EndDialog(hWnd, 0);

	return TRUE;
}

BOOL TakingInForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (LOWORD(wParam))
	{
	case IDC_BUTTON_TAKEIN:
		ret = TakingInForm_OnTakeInButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_EDIT_SPELLING:
		ret = TakingInForm_OnSpellingEditFocusKilled(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}


BOOL TakingInForm_OnTakeInButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR spelling[32];
	TCHAR wordClass[8];
	TCHAR meaning[32];
	TCHAR example[256];
	WordCard wordCard;
	HWND wordCardSetFormWindow;
	WordCardSet* wordCardSet;
	WordCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //2. 끼우기 버튼을 클릭했을 때,
	{
		//2.1 단어카드 에디트 컨트롤에서 단어를 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_GETTEXT, (WPARAM)32, (LPARAM)spelling);
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_WORDCLASS), WM_GETTEXT, (WPARAM)8, (LPARAM)wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_GETTEXT, (WPARAM)32, (LPARAM)meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_GETTEXT, (WPARAM)256, (LPARAM)example);

		//2.2 단어카드를 만든다.
		strcpy(wordCard.word.spelling, spelling);
		strcpy(wordCard.word.wordClass, wordClass);
		strcpy(wordCard.word.meaning, meaning);
		strcpy(wordCard.word.example, example);

		//2.3 단어카드집 윈도우를 찾는다.
		wordCardSetFormWindow = FindWindow("#32770", "단어카드집");

		//2.4 단어카드집 윈도우의 단어카드집에서 끼운다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetFormWindow, GWLP_USERDATA);
		index = TakeIn(wordCardSet, wordCard);

		//2.5 단어카드집 윈도우의 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)index->word.spelling);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)index->word.wordClass);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)index->word.meaning);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)index->word.example);

		//2.6 윈도우를 닫는다.
		EndDialog(hWnd, 0);
	}

	return TRUE;
}

BOOL TakingInForm_OnSpellingEditFocusKilled(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR spelling[32];
	HWND wordCardSetFormWindow;
	WordCardSet* wordCardSet;
	WordCard* (*indexes);
	Long count;
	TCHAR message[10240] = "";
	TCHAR item[1024];
	Long i = 0;

	if (HIWORD(wParam) == EN_KILLFOCUS) //3. 철자 에디트 컨트롤이 포커스를 잃었을 때,
	{
		//3.1 철자 에디트 컨트롤에서 철자를 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_GETTEXT, (WPARAM)32, (LPARAM)spelling);

		//3.2 단어카드집 윈도우를 찾는다.
		wordCardSetFormWindow = FindWindow("#32770", "단어카드집");

		//3.3 단어카드집 윈도우의 단어카드집에서 철자로 찾는다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetFormWindow, GWLP_USERDATA);
		FindBySpelling(wordCardSet, spelling, &indexes, &count);

		//3.4 검색결과가 있으면, 메시지박스로 출력한다.
		while (i < count)
		{
			sprintf(item, "%ld, %s, %s, %s, %s\n", i + 1, indexes[i]->word.spelling, indexes[i]->word.wordClass, indexes[i]->word.meaning, indexes[i]->word.example);
			strcat(message, item);
			i++;
		}

		if (count > 0)
		{
			MessageBox(hWnd, message, "알림", MB_OK);
		}

		if (indexes != NULL)
		{
			free(indexes);
		}
	}

	return TRUE;
}