#include "TakingInForm.h"
#include "WordCardSet.h"
#include "IndexCard.h"
#include "IndexCardSet.h"
#include "resource.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <WinUser.h>
#include <CommCtrl.h>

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

BOOL TakingInForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR wordClasses[][8] = { "명사", "대명사", "동사" , "부사" , "형용사" , "전치사" , "접속사" , "감탄사" };
	Long i;

	//1.1 품사 콤보박스 컨트롤에서 항목들을 추가한다.
	for (i = 0; i < sizeof(wordClasses) / sizeof(wordClasses[0]); i++)
	{
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_WORDCLASS), CB_ADDSTRING, 0, (LPARAM)wordClasses[i]);
	}

	return TRUE;
}

BOOL TakingInForm_OnSpellingEditFocusKilled(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR spelling[32];
	HWND wordCardSetWindow;
	WordCardSet* wordCardSet;
	WordCard* (*indexes);
	Long count;
	TCHAR message[10240] = "";
	Long i = 0;

	if (HIWORD(wParam) == EN_KILLFOCUS) //2. 철자 에디트 컨트롤이 포커스를 잃었을 때,
	{
		//2.1 철자 에디트 컨트롤에서 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_GETTEXT, (WPARAM)32, (LPARAM)spelling);

		//2.2 단어카드집 윈도우를 찾는다.
		wordCardSetWindow = FindWindow("#32770", "단어카드집");

		//2.3 단어카드집 윈도우의 단어카드집에서 철자로 찾는다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetWindow, GWLP_USERDATA);
		FindBySpelling(wordCardSet, spelling, &indexes, &count);
		while (i < count)
		{
			sprintf(message, "%s%d. %s, %s, %s, %s\n", message, i + 1, indexes[i]->word.spelling, indexes[i]->word.wordClass, indexes[i]->word.meaning, indexes[i]->word.example);
			i++;
		}

		//2.4 찾았으면, 
		if (count > 0)
		{
			//2.4.1 메시지박스로 출력한다.
			MessageBox(hWnd, message, "알림", MB_OK);
		}

		if (indexes != NULL)
		{
			free(indexes);
		}

		return TRUE;
	}
}

BOOL TakingInForm_OnTakeInButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR spelling[32];
	TCHAR wordClass[8];
	TCHAR meaning[32];
	TCHAR example[256];
	WordCard wordCard;
	HWND wordCardSetWindow;
	WordCardSet* wordCardSet;
	WordCard* wordCardLink;
	IndexCardSet* indexCardSet;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR parentAlphabet;
	TCHAR alphabet;
	TVINSERTSTRUCT insertStruct = { 0, };
	TCHAR buffer[2];
	HTREEITEM child;

	if (HIWORD(wParam) == BN_CLICKED) //3. 끼우기 버튼을 클릭했을 때,
	{
		//3.1 단어카드에서 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_GETTEXT, (WPARAM)32, (LPARAM)spelling);
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_WORDCLASS), WM_GETTEXT, (WPARAM)8, (LPARAM)wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_GETTEXT, (WPARAM)32, (LPARAM)meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_GETTEXT, (WPARAM)256, (LPARAM)example);

		//3.2 단어카드를 만든다.
		strcpy(wordCard.word.spelling, spelling);
		strcpy(wordCard.word.wordClass, wordClass);
		strcpy(wordCard.word.meaning, meaning);
		strcpy(wordCard.word.example, example);

		//3.3 단어카드집 윈도우를 찾는다.
		wordCardSetWindow = FindWindow("#32770", "단어카드집");

		//3.4 단어카드집 윈도우의 단어카드집에서 끼운다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetWindow, GWLP_USERDATA);
		wordCardLink = TakeIn(wordCardSet, wordCard);

		//3.5 단어카드집 윈도우의 단어카드에서 쓴다.
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.spelling);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.wordClass);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.meaning);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.example);

		//3.6 단어카드집 윈도우의 색인카드집에서 끼운다.
		indexCardSet = (IndexCardSet*)GetProp(wordCardSetWindow, "indexCardSet");
		IndexCardSet_TakeIn(indexCardSet, wordCardLink);

		//3.7 단어카드집 윈도우의 색인카드집에서 정리한다.
		IndexCardSet_Arrange(indexCardSet);

		//3.8 단어카드집 윈도우의 트리뷰 컨트롤에서 알파벳 노드를 찾는다.
		root = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);
		parent = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);
	
		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = buffer;
		item.cchTextMax = 2;
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		parentAlphabet = buffer[0];

		alphabet = wordCardLink->word.spelling[0];
		if (alphabet < 'a')
		{
			alphabet = (char)(((Long)alphabet) + 32);
		}

		while (parent != NULL && parentAlphabet != alphabet)
		{
			parent = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
			parentAlphabet = buffer[0];
		}

		//3.9 찾지 못했다면,
		if (parent == NULL)
		{
			//3.9.1 단어카드집 윈도우의 트리뷰 컨트롤에서 추가한다.
			insertStruct.hParent = root;
			insertStruct.hInsertAfter = TVI_SORT;
			insertStruct.item.mask = TVIF_TEXT;
			sprintf(buffer, "%c\0", alphabet);
			insertStruct.item.pszText = buffer;
			parent = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);
		}

		//3.10 단어카드집 윈도우의 트리뷰 컨트롤에서 철자 노드를 추가한다.
		insertStruct.hParent = parent;
		insertStruct.hInsertAfter = TVI_SORT;
		insertStruct.item.mask = TVIF_TEXT;
		insertStruct.item.pszText = wordCardLink->word.spelling;
		child = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

		//3.11 단어카드집 윈도우의 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);

		//3.12 윈도우를 닫는다.
		EndDialog(hWnd, 0);
	}

	return TRUE;
}

BOOL TakingInForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	//4.1 윈도우를 닫는다.
	EndDialog(hWnd, 0);

	return TRUE;
}