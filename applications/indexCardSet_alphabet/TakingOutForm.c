#include "TakingOutForm.h"
#include "WordCardSet.h"
#include "indexCard.h"
#include "IndexCardSet.h"
#include "resource.h"

#include <stdio.h>
#include <string.h>
#include <WinUser.h>
#include <CommCtrl.h>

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
	HWND wordCardSetWindow;
	WordCard wordCard;
	WordCardSet* wordCardSet;
	IndexCardSet* indexCardSet;
	TCHAR alphabet;
	WordCard* wordCardLink;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR buffer[2];
	TCHAR parentAlphabet;
	HTREEITEM child;
	IndexCard* indexCardLink;
	Long index;
	Long i = 0;
	TCHAR spelling[32];

	//1.1 단어카드집 윈도우를 찾는다.
	wordCardSetWindow = FindWindow("#32770", "단어카드집");

	//1.2 단어카드집 윈도우의 단어카드집에서 꺼낸다.
	wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetWindow, GWLP_USERDATA);
	wordCardLink = wordCardSet->current;
	wordCard = TakeOut(wordCardSet, wordCardLink);

	//1.3 단어카드에서 쓴다.
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCard.word.spelling);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCard.word.wordClass);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCard.word.meaning);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCard.word.example);

	//1.4 단어카드집 윈도우의 색인카드집에서 꺼낸다.
	alphabet = wordCard.word.spelling[0];
	if (alphabet < 'a')
	{
		alphabet = (char)(((Long)alphabet) + 32);
	}

	indexCardSet = (IndexCardSet*)GetProp(wordCardSetWindow, "indexCardSet");
	IndexCardSet_TakeOut(indexCardSet, alphabet, wordCardLink);

	//1.5 단어카드집 윈도우의 트리뷰 컨트롤에서 알파벳 노드를 찾는다.
	root = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);
	parent = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

	item.mask = TVIF_TEXT;
	item.hItem = parent;
	item.pszText = buffer;
	item.cchTextMax = 2;
	SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
	parentAlphabet = buffer[0];

	while (parent != NULL && parentAlphabet != alphabet)
	{
		parent = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
		item.hItem = parent;
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		parentAlphabet = buffer[0];
	}

	//1.6 단어카드집 윈도우의 트리뷰 컨트롤에서 철자노드를 찾는다.
	child = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);
	item.hItem = child;
	item.pszText = spelling;
	item.cchTextMax = 32;
	SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

	while (child != NULL && strcmp(spelling, wordCard.word.spelling) != 0)
	{
		child = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
		item.hItem = child;
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
	}

	//1.7 단어카드집 윈도우의 트리뷰 컨트롤에서 철자노드를 삭제한다.
	SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_DELETEITEM, 0, (LPARAM)child);

	//1.8 알파벳 노드의 자식노드가 없다면,
	child = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);
	if (child == NULL)
	{
		//1.8.1 단어카드집 윈도우의 트리뷰 컨트롤에서 삭제한다.
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_DELETEITEM, 0, (LPARAM)parent);
	}

	//1.9 남은 명함이 있으면,
	if (wordCardSet->current != NULL)
	{
		//1.9.1 단어카드집 윈도우의 단어카드집에서 쓴다.
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.spelling);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.wordClass);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.meaning);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.example);


		//1.9.2 단어카드집 윈도우의 트리뷰 컨트롤에서 알파벳 노드를 찾는다.
		alphabet = wordCardSet->current->word.spelling[0];
		if (alphabet < 'a')
		{
			alphabet = (char)(((Long)alphabet) + 32);
		}

		parent = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.hItem = parent;
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		parentAlphabet = buffer[0];

		while (parent != NULL && parentAlphabet != alphabet)
		{
			parent = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
			parentAlphabet = buffer[0];
		}

		//1.9.3 단어카드집 윈도우의 트리뷰컨트롤에서 철자노드를 찾는다.
		indexCardLink = IndexCardSet_Find(indexCardSet, alphabet);
		index = IndexCard_Find(indexCardLink, wordCardSet->current);

		child = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		i = 0;
		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		//1.9.4 단어카드집 윈도우의 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
	}
	else //1.10 남은 명함이 없으면,
	{
		//1.10.1 단어카드집 윈도우의 단어카드에서 공란으로 쓴다.
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)"");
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
	HWND wordCardSetWindow;
	WordCard* wordCardLink;
	IndexCardSet* indexCardSet;
	TCHAR alphabet;
	TCHAR buffer[2];
	HTREEITEM root;
	HTREEITEM parent;
	TCHAR parentAlphabet;
	TVITEM item = { 0, };
	TVINSERTSTRUCT insertStruct = { 0, };
	HTREEITEM child;
	WordCardSet* wordCardSet;

	//2.1 메시지 박스를 출력한다.
	selection = MessageBox(hWnd, "끼우시겠습니까?", "알림", MB_YESNOCANCEL);

	//2.2 선택이 "예"라면,
	if (selection == IDYES)
	{
		//2.2.1 단어카드에서 읽는다.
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
		wordCardSetWindow = FindWindow("#32770", "단어카드집");

		//2.2.4 단어카드집 윈도우의 단어카드집에서 끼운다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetWindow, GWLP_USERDATA);
		wordCardLink = TakeIn(wordCardSet, wordCard);

		//2.2.5 단어카드집 윈도우의 단어카드에서 쓴다.
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.spelling);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.wordClass);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.meaning);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardSet->current->word.example);

		//2.2.6 단어카드집 윈도우의 색인카드집에서 끼운다.
		indexCardSet = (IndexCardSet*)GetProp(wordCardSetWindow, "indexCardSet");
		IndexCardSet_TakeIn(indexCardSet, wordCardLink);
		IndexCardSet_Arrange(indexCardSet);

		//2.2.7 단어카드집 윈도우의 트리뷰 컨트롤에서 알파벳 노드를 찾는다.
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

		//2.2.8 알파벳 노드가 없으면,
		if (parent == NULL)
		{
			//2.2.8.1 단어카드집 윈도우의 트리뷰 컨트롤에서 추가한다.
			insertStruct.hParent = root;
			insertStruct.hInsertAfter = TVI_SORT;
			insertStruct.item.mask = TVIF_TEXT;
			sprintf(buffer, "%c\0", alphabet);
			insertStruct.item.pszText = buffer;
			parent = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);
		}

		//2.2.9 단어카드집 윈도우의 트리뷰 컨트롤에서 철자노드를 추가한다.
		insertStruct.hParent = parent;
		insertStruct.hInsertAfter = TVI_SORT;
		insertStruct.item.mask = TVIF_TEXT;
		insertStruct.item.pszText = wordCardLink->word.spelling;
		child = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

		//2.2.10 단어카드집 윈도우의 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);

		//2.2.11 윈도우를 닫는다.
		EndDialog(hWnd, 0);
	}
	else if (selection == IDNO) //2.3 선택이 "아니오"라면,
	{
		EndDialog(hWnd, 0); //2.3.1. 윈도우를 닫는다.
	}

	return TRUE;
}