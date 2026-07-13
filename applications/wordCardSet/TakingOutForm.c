#include "TakingOutForm.h"
#include "WordCardSet.h"
#include "resource.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <WinUser.h>

#pragma warning(disable:4996)

BOOL CALLBACK TakingOutFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
	case WM_INITDIALOG:
		ret = TakingOutForm_OnInitDialog(hWnd, wParam, lParam);
		break;
	case WM_CLOSE:
		ret = TakingOutForm_OnClose(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL TakingOutForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	HWND wordCardSetFormWindow;
	WordCard wordCard;
	WordCardSet* wordCardSet;

	//1.1 단어카드집 윈도우를 찾는다.
	wordCardSetFormWindow = FindWindow("#32770", "단어카드집");

	//1.2 단어카드집 윈도우의 단어카드집에서 꺼낸다.
	wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetFormWindow, GWLP_USERDATA);
	wordCard = TakeOut(wordCardSet, wordCardSet->current);

	//1.3 단어카드 정적 컨트롤에서 쓴다.
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCard.word.spelling);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCard.word.wordClass);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCard.word.meaning);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCard.word.example);

	//1.4 남은 단어카드가 있으면, 단어카드집 윈도우의 정적 컨트롤에서 쓴다.
	if (wordCardSet->current != NULL)
	{
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.spelling);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.wordClass);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.meaning);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.example);
	}
	else //1.5 없으면, 단어카드집 윈도우의 단어카드 정적 컨트롤에서 공란으로 쓴다.
	{
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)"");
	}

	return TRUE;
}

BOOL TakingOutForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	int selection;
	TCHAR spelling[32];
	TCHAR wordClass[8];
	TCHAR meaning[32];
	TCHAR example[256];
	WordCard wordCard;
	HWND wordCardSetFormWindow;
	WordCardSet* wordCardSet;
	WordCard* index;

	//2.1 메시지 박스를 출력한다.
	selection = MessageBox(hWnd, "다시 끼우시겠습니까?", "알림", MB_YESNOCANCEL);

	if (selection == IDYES)
	{
		//2.2.1 단어카드 정적 컨트롤에서 단어를 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_GETTEXT, (WPARAM)32, (LPARAM)spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_GETTEXT, (WPARAM)8, (LPARAM)wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_GETTEXT, (WPARAM)32, (LPARAM)meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_GETTEXT, (WPARAM)256, (LPARAM)example);

		//2.2.2 단어카드를 만든다.
		strcpy(wordCard.word.spelling, spelling);
		strcpy(wordCard.word.wordClass, wordClass);
		strcpy(wordCard.word.meaning, meaning);
		strcpy(wordCard.word.example, example);

		//2.2.3 단어카드집 윈도우를 찾는다.
		wordCardSetFormWindow = FindWindow("#32770", "단어카드집");

		//2.2.4 단어카드집 윈도우의 단어카드집에서 끼운다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetFormWindow, GWLP_USERDATA);
		index = TakeIn(wordCardSet, wordCard);

		//2.2.5 단어카드집 윈도우의 단어카드 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)index->word.spelling);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)index->word.wordClass);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)index->word.meaning);
		SendMessage(GetDlgItem(wordCardSetFormWindow, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)index->word.example);

		//2.2.6 윈도우를 닫는다.
		EndDialog(hWnd, 0);
	}
	else if (selection == IDNO) //2.3 아니오를 선택했다면,
	{
		EndDialog(hWnd, 0); //2.3.1 윈도우를 닫는다.
	}

	return TRUE;
}