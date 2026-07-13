#include "WordCardSetForm.h"
#include "TakingInForm.h"
#include "FindingForm.h"
#include "TakingOutForm.h"
#include "ExportingForm.h"
#include "PracticingForm.h"
#include "WordCardSet.h"
#include "IndexCard.h"
#include "IndexCardSet.h"
#include "resource.h"

#include <stdio.h>
#include <stdlib.h>
#include <WinUser.h>
#include <commctrl.h>

#pragma warning(disable:4996)
#if 0
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	int response;

	response = DialogBox(hInstance, MAKEINTRESOURCE(IDD_WORDCARDSETFORM), NULL, WordCardSetFormProc);

	return response;
}
#endif
BOOL CALLBACK WordCardSetFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
	case WM_INITDIALOG:
		ret = WordCardSetForm_OnInitDialog(hWnd, wParam, lParam);
		break;
	case WM_COMMAND:
		ret = WordCardSetForm_OnCommand(hWnd, wParam, lParam);
		break;	
	case WM_NOTIFY:
		ret = WordCardSetForm_OnNotify(hWnd, wParam, lParam);
		break;
	case WM_CLOSE:
		ret = WordCardSetForm_OnClose(hWnd, wParam, lParam);
		break;	
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL WordCardSetForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (LOWORD(wParam))
	{
	case IDC_BUTTON_TAKEIN:
		ret = WordCardSetForm_OnTakeInButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_FIND:
		ret = WordCardSetForm_OnFindButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_TAKEOUT:
		ret = WordCardSetForm_OnTakeOutButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_ARRANGE:
		ret = WordCardSetForm_OnArrangeButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_FIRST:
		ret = WordCardSetForm_OnFirstButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_PREVIOUS:
		ret = WordCardSetForm_OnPreviousButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_NEXT:
		ret = WordCardSetForm_OnNextButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_LAST:
		ret = WordCardSetForm_OnLastButtonClicked(hWnd, wParam, lParam);
		break;
	case ID_FILE_NEW:
		ret = WordCardSetForm_OnNewMenuClicked(hWnd, wParam, lParam);
		break;
	case ID_FILE_IMPORT:
		ret = WordCardSetForm_OnImportMenuClicked(hWnd, wParam, lParam);
		break;
	case ID_FILE_EXPORT:
		ret = WordCardSetForm_OnExportMenuClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_PRACTICE:
		ret = WordCardSetForm_OnPracticeButtonClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL WordCardSetForm_OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (wParam)
	{
	case IDC_TREE_INDEXCARDSET:
		ret = WordCardSetForm_OnTreeViewSpellingNodeDoubleClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL WordCardSetForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	IndexCardSet* indexCardSet;
	Long count;
	WordCard* previous = NULL;
	WordCard* wordCardLink = NULL;
	TVINSERTSTRUCT insertStruct = { 0, };
	IndexCard(*indexCards);
	Long i = 0;
	Long j;
	HTREEITEM root;
	HTREEITEM parent;
	TCHAR alphabet;
	TVITEM item = { 0, };
	TCHAR parentAlphabet;
	HTREEITEM child;
	IndexCard* indexCardLink;
	Long index;
	TCHAR buffer[2];
	HMENU menuBar;
	HMENU menuFile;

	//1.1 단어카드집을 만든다.
	wordCardSet = (WordCardSet*)malloc(sizeof(WordCardSet));
	WordCardSet_Create(wordCardSet);
	SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)wordCardSet);

	//1.2 색인카드집을 만든다.
	indexCardSet = (IndexCardSet*)malloc(sizeof(IndexCardSet));
	IndexCardSet_Create(indexCardSet);
	SetProp(hWnd, "indexCardSet", (HANDLE)indexCardSet);

	//1.3 단재카드집에서 적재한다.
	count = Load(wordCardSet);

	//1.4 적재한 만큼, 색인카드집에서 끼운다.
	if (count > 0)
	{
		wordCardLink = WordCardSet_First(wordCardSet);
	}
	while (wordCardLink != previous)
	{
		IndexCardSet_TakeIn(indexCardSet, wordCardLink);
		previous = wordCardLink;
		wordCardLink = WordCardSet_Next(wordCardSet);
	}

	//1.5 트리뷰 컨트롤에서 루트 노드를 추가한다.
	insertStruct.hParent = NULL;
	insertStruct.hInsertAfter = TVI_LAST;
	insertStruct.item.mask = TVIF_TEXT;
	insertStruct.item.pszText = "알파벳들";
	root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

	//1.6 단어카드가 있다면,
	if (count > 0)
	{
		//1.6.1 단어카드집의 첫번째 위치로 이동한다.
		wordCardLink = WordCardSet_First(wordCardSet);

		//1.6.2 단어카드에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.example);

		//1.6.3 색인카드집에서 정리한다.
		IndexCardSet_Arrange(indexCardSet);

		//1.6.4 색인카드집에서 목록을 만든다.
		MakeList(indexCardSet, &indexCards, &count);

		//1.6.5 트리뷰 컨트롤에서 노드들을 추가한다.
		while (i < count)
		{
			insertStruct.hParent = root;
			sprintf(buffer, "%c\0", indexCards[i].index.alphabet);
			insertStruct.item.pszText = buffer;
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);
		
			j = 0;
			while (j < indexCards[i].length)
			{
				insertStruct.hParent = parent;
				wordCardLink = IndexCard_GetAt(indexCards + i, j);
				insertStruct.item.pszText = wordCardLink->word.spelling;
				SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);
			
				j++;
			}

			i++;
		}

		//1.6.6 트리뷰 컨트롤에서 알파벳 노드를 찾는다.
		wordCardLink = WordCardSet_First(wordCardSet);
		alphabet = wordCardLink->word.spelling[0];
		if (alphabet < 'a')
		{
			alphabet = (char)(((Long)alphabet) + 32);
		}

		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = buffer;
		item.cchTextMax = 2;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		parentAlphabet = buffer[0];

		while (parent != NULL && parentAlphabet != alphabet)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
			parentAlphabet = buffer[0];
		}

		//1.6.7 트리뷰 컨트롤에서 철자노드를 찾는다.
		indexCardLink = IndexCardSet_Find(indexCardSet, alphabet);
		index = IndexCard_Find(indexCardLink, wordCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		i = 0;
		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		//1.6.8 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);

		if (indexCards != NULL)
		{
			free(indexCards);
		}

		return FALSE;
	}
}

BOOL WordCardSetForm_OnTakeInButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED) //2. 끼우기 버튼을 클릭했을 때,
	{
		//2.1 끼우기 윈도우를 출력한다.
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_TAKINGINFORM), NULL, TakingInFormProc);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED) //3. 찾기 버튼을 클릭했을 때,
	{
		//3.1 찾기 윈도우를 출력한다.
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_FINDINGFORM), NULL, FindingFormProc);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnTakeOutButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED) //4. 꺼내기 버튼을 클릭했을 때,
	{
		//4.1 꺼내기 윈도우를 출력한다.
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_TAKINGOUTFORM), NULL, TakingOutFormProc);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnArrangeButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	IndexCardSet* indexCardSet;
	IndexCard(*indexCards);
	Long count;
	HTREEITEM root;
	TVINSERTSTRUCT insertStruct = { 0, };
	Long i = 0;
	Long j;
	HTREEITEM parent;
	WordCard* wordCardLink;
	WordCardSet* wordCardSet;
	TCHAR alphabet;
	TVITEM item = { 0, };
	TCHAR parentAlphabet;
	HTREEITEM child;
	IndexCard* indexCardLink;
	Long index;
	TCHAR buffer[2];

	if (HIWORD(wParam) == BN_CLICKED) //5. 정리하기 버튼이 클릭됐을 때,
	{
		//5.1 색인카드집에서 정리한다.
		indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
		IndexCardSet_Arrange(indexCardSet);

		//5.2 색인카드집에서 목록을 만든다.
		MakeList(indexCardSet, &indexCards, &count);

		//5.3 트리뷰 컨트롤에서 모든 노드들을 삭제한다.
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_DELETEITEM, 0, (LPARAM)TVI_ROOT);

		//5.4 트리뷰 컨트롤에서 노드들을 추가한다.
		insertStruct.hParent = NULL;
		insertStruct.hInsertAfter = TVI_LAST;
		insertStruct.item.mask = TVIF_TEXT;
		insertStruct.item.pszText = "알파벳들";

		root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

		while (i < count)
		{
			insertStruct.hParent = root;
			sprintf(buffer, "%c\0", indexCards[i].index.alphabet);
			insertStruct.item.pszText = buffer;
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

			j = 0;
			while (j < indexCards[i].length)
			{
				insertStruct.hParent = parent;
				wordCardLink = IndexCard_GetAt(indexCards + i, j);
				insertStruct.item.pszText = wordCardLink->word.spelling;
				SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

				j++;
			}

			i++;
		}

		if (indexCards != NULL)
		{
			free(indexCards);
		}

		//5.5 단어카드집에서 첫번째 위치로 이동한다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		wordCardLink = WordCardSet_First(wordCardSet);

		//5.6 단어카드에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.example);

		//5.7 트리뷰 컨트롤에서 알파벳 노드를 찾는다.
		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = buffer;
		item.cchTextMax = 2;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		parentAlphabet = buffer[0];

		alphabet = wordCardLink->word.spelling[0];
		if (alphabet < 'a')
		{
			alphabet = (char)(((Long)alphabet) + 32);
		}

		while (parent != NULL && parentAlphabet != alphabet)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
			parentAlphabet = buffer[0];
		}

		//5.8 트리뷰 컨트롤에서 철자노드를 찾는다.
		indexCardLink = IndexCardSet_Find(indexCardSet, alphabet);
		index = IndexCard_Find(indexCardLink, wordCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		i = 0;
		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		//5.9 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnFirstButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	WordCard* wordCardLink;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR alphabet;
	TCHAR parentAlphabet;
	HTREEITEM child;
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;
	Long index;
	Long i = 0;
	TCHAR buffer[2];

	if (HIWORD(wParam) == BN_CLICKED) //6. 처음 버튼을 클릭했을 때,
	{
		//6.1 단어카드집에서 첫번째 위치로 이동한다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		wordCardLink = WordCardSet_First(wordCardSet);

		//6.2 단어카드에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.example);

		//6.3 트리뷰 컨트롤에서 알파벳 노드를 찾는다.
		alphabet = wordCardLink->word.spelling[0];
		if (alphabet < 'a')
		{
			alphabet = (char)(((Long)alphabet) + 32);
		}

		root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);
		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = buffer;
		item.cchTextMax = 2;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		parentAlphabet = buffer[0];

		while (parent != NULL && parentAlphabet != alphabet)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
			parentAlphabet = buffer[0];
		}

		//6.4 트리뷰 컨트롤에서 철자 노드를 찾는다.
		indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
		indexCardLink = IndexCardSet_Find(indexCardSet, alphabet);
		index = IndexCard_Find(indexCardLink, wordCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		i = 0;
		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		//6.5 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnPreviousButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	WordCard* wordCardLink;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR alphabet;
	TCHAR parentAlphabet;
	HTREEITEM child;
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;
	Long index;
	Long i = 0;
	TCHAR buffer[2];

	if (HIWORD(wParam) == BN_CLICKED) //7. 이전 버튼을 클릭했을 때,
	{
		//7.1 단어카드집에서 이전 위치로 이동한다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		wordCardLink = WordCardSet_Previous(wordCardSet);

		//7.2 단어카드에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.example);

		//7.3 트리뷰 컨트롤에서 알파벳 노드를 찾는다.
		alphabet = wordCardLink->word.spelling[0];
		if (alphabet < 'a')
		{
			alphabet = (char)(((Long)alphabet) + 32);
		}

		root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);
		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = buffer;
		item.cchTextMax = 2;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		parentAlphabet = buffer[0];

		while (parent != NULL && parentAlphabet != alphabet)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
			parentAlphabet = buffer[0];
		}

		//7.4 트리뷰 컨트롤에서 철자 노드를 찾는다.
		indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
		indexCardLink = IndexCardSet_Find(indexCardSet, alphabet);
		index = IndexCard_Find(indexCardLink, wordCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		i = 0;
		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		//7.5 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnNextButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	WordCard* wordCardLink;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR alphabet;
	TCHAR parentAlphabet;
	HTREEITEM child;
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;
	Long index;
	Long i = 0;
	TCHAR buffer[2];

	if (HIWORD(wParam) == BN_CLICKED) //8. 다음 버튼을 클릭했을 때,
	{
		//8.1 단어카드집에서 다음 위치로 이동한다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		wordCardLink = WordCardSet_Next(wordCardSet);

		//8.2 단어카드에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.example);

		//8.3 트리뷰 컨트롤에서 알파벳 노드를 찾는다.
		alphabet = wordCardLink->word.spelling[0];
		if (alphabet < 'a')
		{
			alphabet = (char)(((Long)alphabet) + 32);
		}

		root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);
		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = buffer;
		item.cchTextMax = 2;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		parentAlphabet = buffer[0];

		while (parent != NULL && parentAlphabet != alphabet)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
			parentAlphabet = buffer[0];
		}

		//8.4 트리뷰 컨트롤에서 철자 노드를 찾는다.
		indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
		indexCardLink = IndexCardSet_Find(indexCardSet, alphabet);
		index = IndexCard_Find(indexCardLink, wordCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		i = 0;
		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		//8.5 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnLastButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	WordCard* wordCardLink;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR alphabet;
	TCHAR parentAlphabet;
	HTREEITEM child;
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;
	Long index;
	Long i = 0;
	TCHAR buffer[2];

	if (HIWORD(wParam) == BN_CLICKED) //9. 마지막 버튼을 클릭했을 때,
	{
		//9.1 단어카드집에서 마지막 위치로 이동한다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		wordCardLink = WordCardSet_Last(wordCardSet);

		//9.2 단어카드에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.example);

		//9.3 트리뷰 컨트롤에서 알파벳 노드를 찾는다.
		alphabet = wordCardLink->word.spelling[0];
		if (alphabet < 'a')
		{
			alphabet = (char)(((Long)alphabet) + 32);
		}

		root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);
		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = buffer;
		item.cchTextMax = 2;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		parentAlphabet = buffer[0];

		while (parent != NULL && parentAlphabet != alphabet)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
			parentAlphabet = buffer[0];
		}

		//9.4 트리뷰 컨트롤에서 철자 노드를 찾는다.
		indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
		indexCardLink = IndexCardSet_Find(indexCardSet, alphabet);
		index = IndexCard_Find(indexCardLink, wordCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		i = 0;
		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		//9.5 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnTreeViewSpellingNodeDoubleClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	HTREEITEM selected;
	HTREEITEM child;
	HTREEITEM parent;
	Long index = 0;
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;
	TCHAR alphabet;
	TVITEM item = { 0, };
	WordCard* wordCardLink;
	WordCardSet* wordCardSet;
	TCHAR buffer[2];

	if (((LPNMHDR)lParam)->code == NM_DBLCLK) //10. 트리뷰 컨트롤의 철자노드를 더블클릭 했을 때,
	{
		//10.1 철자노드를 읽는다.
		selected = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CARET, (LPARAM)NULL);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)selected);

		if (child == NULL)
		{
			//10.2 부모노드를 읽는다.
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_PARENT, (LPARAM)selected);

			//10.3 철자노드가 몇번째 자식인지 센다.
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);
			while (child != NULL && child != selected)
			{
				index++;
				child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			}

			//10.4 색인카드집에서 찾는다.
			indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
			item.mask = TVIF_TEXT;
			item.hItem = parent;
			item.pszText = buffer;
			item.cchTextMax = 2;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
			alphabet = buffer[0];
			
			indexCardLink = IndexCardSet_Find(indexCardSet, alphabet);

			//10.5 색인카드에서 찾는다.
			wordCardLink = IndexCard_GetAt(indexCardLink, index);

			//10.6 단어카드집에서 이동한다.
			wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
			wordCardLink = WordCardSet_Move(wordCardSet, wordCardLink);

			//10.7 단어카드에서 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.spelling);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.wordClass);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.meaning);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.example);
		}
	}

	return TRUE;
}

BOOL WordCardSetForm_OnNewMenuClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	int selection;
	WordCardSet* wordCardSet;
	IndexCardSet* indexCardSet;
	TVINSERTSTRUCT insertStruct = { 0, };

	//12.1 메시지 박스를 출력한다.
	selection = MessageBox(hWnd, "현재 단어카드집이 지워집니다. 새로 만드시겠습니까?", "경고", MB_OKCANCEL);

	//12.2 선택이 "예"라면,
	if (selection == IDOK)
	{
		//12.2.1 단어카드집에서 비운다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		TakeOutAll(wordCardSet);

		//12.2.2 단어카드집에서 공란으로 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)"");

		//12.2.3 색인카드집에서 비운다.
		indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
		IndexCardSet_TakeOutAll(indexCardSet);

		//12.2.4 트리뷰 컨트롤에서 모든 항목들을 지운다.
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_DELETEITEM, 0, (LPARAM)TVI_ROOT);

		//12.2.5 트리뷰 컨트롤에서 루트 노드를 추가한다.
		insertStruct.hParent = NULL;
		insertStruct.hInsertAfter = TVI_LAST;
		insertStruct.item.mask = TVIF_TEXT;
		insertStruct.item.pszText = "알파벳들";

		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnImportMenuClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	OPENFILENAME openFileName = { 0, };
	TCHAR fileName[256] = "";
	int selection;
	WordCardSet* wordCardSet;
	IndexCardSet* indexCardSet;
	WordCard* wordCardLink;
	WordCard* previous = NULL;
	TVINSERTSTRUCT insertStruct = { 0, };
	IndexCard(*indexCards);
	Long count;
	Long i = 0;
	Long j;
	HTREEITEM root;
	HTREEITEM parent;
	TCHAR buffer[2];
	TVITEM item = { 0, };
	TCHAR parentAlphabet;
	TCHAR alphabet;
	IndexCard* indexCardLink;
	Long index;
	HTREEITEM child;
	TCHAR currentDirectory[256];
	TCHAR wordCardSetDiretory[288];

	//13.1 파일열기 대화상자를 출력한다.
	openFileName.lStructSize = sizeof(OPENFILENAME);
	openFileName.hwndOwner = hWnd;
	openFileName.lpstrFile = fileName;
	openFileName.nMaxFile = 256;

	openFileName.lpstrFilter = "Dat Files\0*.dat\0";
	openFileName.nFilterIndex = 1;
	openFileName.lpstrFileTitle = NULL;
	openFileName.nMaxFileTitle = 0;
	GetCurrentDirectory(256, currentDirectory);
	sprintf(wordCardSetDiretory, "%s\\wordCardSet\\", currentDirectory);
	openFileName.lpstrInitialDir = wordCardSetDiretory;
	openFileName.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	GetOpenFileName(&openFileName);

	SetCurrentDirectory(currentDirectory);

	//13.2 파일을 선택했다면,
	if (fileName[0] != '\0')
	{
		//13.2.1 메시지 박스를 출력한다.
		selection = MessageBox(hWnd, "가져온 이후엔 되돌릴 수 없습니다. 정말 하시겠습니까?", "경고", MB_YESNO);

		//13.2.2 선택이 "예"라면,
		if (selection == IDYES)
		{
			//13.2.2.1 단어카드집에서 가져온다.
			wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
			Import(wordCardSet, fileName);

			//13.2.2.2 색인카드집에서 비운다.
			indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
			IndexCardSet_TakeOutAll(indexCardSet);

			//13.2.2.3 처음부터 끝까지 색인카드집에서 추가한다.
			wordCardLink = WordCardSet_First(wordCardSet);
			while (wordCardLink != previous)
			{
				IndexCardSet_TakeIn(indexCardSet, wordCardLink);
				previous = wordCardLink;
				wordCardLink = WordCardSet_Next(wordCardSet);
			}

			//13.2.2.4 색인카드집에서 정리한다.
			IndexCardSet_Arrange(indexCardSet);

			//13.2.2.5 트리뷰 컨트롤에서 모든 항목들을 삭제한다.
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_DELETEITEM, 0, (LPARAM)TVI_ROOT);

			//13.2.2.6 트리뷰 컨트롤에서 항목들을 추가한다.
			MakeList(indexCardSet, &indexCards, &count);
			
			insertStruct.hParent = NULL;
			insertStruct.hInsertAfter = TVI_LAST;
			insertStruct.item.mask = TVIF_TEXT;
			insertStruct.item.pszText = "알파벳들";

			root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

			while (i < count)
			{
				insertStruct.hParent = root;
				sprintf(buffer, "%c\0", indexCards[i].index.alphabet);
				insertStruct.item.pszText = buffer;
				parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

				j = 0;
				while (j < indexCards[i].length)
				{
					insertStruct.hParent = parent;
					wordCardLink = IndexCard_GetAt(indexCards + i, j);
					insertStruct.item.pszText = wordCardLink->word.spelling;
					SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);
					j++;
				}
				i++;
			}

			if (indexCards != NULL)
			{
				free(indexCards);
			}

			//13.2.2.7 단어카드집에서 첫번째 위치로 이동한다.
			wordCardLink = WordCardSet_First(wordCardSet);

			//13.2.2.8 단어카드에서 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.spelling);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.wordClass);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.meaning);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.example);

			//13.2.2.9 트리뷰 컨트롤에서 선택한다.
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

			item.mask = TVIF_TEXT;
			item.hItem = parent;
			item.pszText = buffer;
			item.cchTextMax = 2;

			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
			parentAlphabet = buffer[0];

			alphabet = wordCardLink->word.spelling[0];
			if (alphabet < 'a')
			{
				alphabet = (char)(((Long)alphabet) + 32);
			}

			while (parent != NULL && parentAlphabet != alphabet)
			{
				parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
				item.hItem = parent;
				SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
				parentAlphabet = buffer[0];
			}

			indexCardLink = IndexCardSet_Find(indexCardSet, alphabet);
			index = IndexCard_Find(indexCardLink, wordCardLink);

			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

			i = 0;
			while (i < index && child != NULL)
			{
				child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
				i++;
			}

			SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
		}
	}

	return TRUE;
}

BOOL WordCardSetForm_OnExportMenuClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {

	//14.1 내보내기 윈도우를 출력한다.
	DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_EXPORTINGFORM), NULL, ExportingFormProc);

	return TRUE;
}

BOOL WordCardSetForm_OnPracticeButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {

	//15.1 연습하기 윈도우를 출력한다.
	DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_PRACTICINGFORM), NULL, PracticingFormProc);

	return TRUE;
}


BOOL WordCardSetForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	IndexCardSet* indexCardSet;

	wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);

	if (wordCardSet != NULL)
	{
		Save(wordCardSet); //11.1 단어카드집에서 저장한다.
		WordCardSet_Destroy(wordCardSet); //11.2 단어카드집을 지운다.
		free(wordCardSet);
	}

	//11.3 색인카드집을 지운다.
	indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
	if (indexCardSet != NULL)
	{
		IndexCardSet_Destroy(indexCardSet);
		free(indexCardSet);
	}
	RemoveProp(hWnd, "indexCardSet");

	//11.4 윈도우를 닫는다.
	EndDialog(hWnd, 0);

	return TRUE;
}