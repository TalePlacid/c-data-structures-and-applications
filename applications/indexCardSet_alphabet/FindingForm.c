#include "FindingForm.h"
#include "WordCardSet.h"
#include "indexCard.h"
#include "IndexCardSet.h"
#include "resource.h"

#include <stdio.h>
#include <stdlib.h>
#include <WinUser.h>
#include <commctrl.h>

#pragma warning(disable:4996)

BOOL CALLBACK FindingFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam){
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
	case IDC_BUTTON_FIND:
		ret = FindingForm_OnFindButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_RADIO_SPELLING:
		ret = FindingForm_OnSpellingRadioButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_RADIO_MEANING:
		ret = FindingForm_OnMeaningRadioButtonClicked(hWnd, wParam, lParam);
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
	case IDC_BUTTON_SELECT:
		ret = FindingForm_OnSelectButtonClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL FindingForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	
	//1.1 철자 라디오 버튼을 선택한다.
	SendMessage(GetDlgItem(hWnd, IDC_RADIO_SPELLING), BM_SETCHECK, BST_CHECKED, 0);
	
	//1.2 뜻 에디트 컨트롤에서 비활성화한다.
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_MEANING), WM_ENABLE, FALSE, 0);

	return TRUE;
}

BOOL FindingForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	int spellingRadioButton;
	int meaningRadioButton;
	TCHAR spelling[32];
	TCHAR meaning[32];
	HWND wordCardSetWindow;
	WordCardSet* wordCardSet;
	WordCard* (*indexes);
	Long count;
	Long index;

	if (HIWORD(wParam) == BN_CLICKED) //2. 찾기 버튼을 클릭했을 때,
	{
		//2.1 라디오 버튼들을 읽는다.
		spellingRadioButton = SendMessage(GetDlgItem(hWnd, IDC_RADIO_SPELLING), BM_GETCHECK, 0, 0);
		meaningRadioButton = SendMessage(GetDlgItem(hWnd, IDC_RADIO_MEANING), BM_GETCHECK, 0, 0);

		//2.2 철자 에디트 컨트롤에서 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_SPELLING), WM_GETTEXT, (WPARAM)32, (LPARAM)spelling);

		//2.3 뜻 에디트 컨트롤에서 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_MEANING), WM_GETTEXT, (WPARAM)32, (LPARAM)meaning);

		//2.4 단어카드집 윈도우를 읽는다.
		wordCardSetWindow = FindWindow("#32770", "단어카드집");
		wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetWindow, GWLP_USERDATA);

		indexes = (WordCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		if (indexes != NULL)
		{
			free(indexes);
			indexes = NULL;
		}

		//2.5 철자 라디오 버튼이 선택되었다면,
		if (spellingRadioButton == BST_CHECKED)
		{
			//2.5.1 단어카드집 윈도우의 단어카드집에서 철자로 찾는다.
			FindBySpelling(wordCardSet, spelling, &indexes, &count);
		}
		else if (meaningRadioButton == BST_CHECKED) //2.6 뜻 라디오 버튼이 선택되었다면,
		{
			//2.6.1 단어카드집 윈도우의 단어카드집에서 뜻으로 찾는다.
			FindByMeaning(wordCardSet, meaning, &indexes, &count);
		}
		SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)indexes);
		SetProp(hWnd, "count", (HANDLE)count);

		//2.7 찾았으면,
		if (count > 0)
		{
			//2.7.1 검색결과의 첫번째 위치로 이동한다.
			index = 0;
			SetProp(hWnd, "index", (HANDLE)index);

			//2.7.2 단어카드에서 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.spelling);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.wordClass);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.meaning);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.example);
		}
		else //2.8 찾지 못했으면,
		{
			//2.8.1 단어카드에서 공란으로 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)"");
		}
	}

	return TRUE;
}

BOOL FindingForm_OnSpellingRadioButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED) //3. 철자 라디오 버튼을 클릭했을 때,
	{
		//3.1 뜻 에디트 컨트롤에서 공란으로 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_MEANING), WM_SETTEXT, 0, (LPARAM)"");

		//3.2 뜻 에디트 컨트롤에서 비활성화 한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_MEANING), WM_ENABLE, FALSE, 0);

		//3.3 철자 에디트 컨트로에서 활성화 한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_SPELLING), WM_ENABLE, TRUE, 0);
	}

	return TRUE;
}

BOOL FindingForm_OnMeaningRadioButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED) //4. 뜻 라디오 버튼을 클릭했을 때,
	{
		//4.1 철자 에디트 컨트롤에서 공란으로 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_SPELLING), WM_SETTEXT, 0, (LPARAM)"");

		//4.2 철자 에디트 컨트롤에서 비활성화 한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_SPELLING), WM_ENABLE, FALSE, 0);

		//4.3 뜻 에디트 컨트로에서 활성화 한다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CONDITION_MEANING), WM_ENABLE, TRUE, 0);
	}

	return TRUE;
}

BOOL FindingForm_OnFirstButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	WordCard* (*indexes);

	if (HIWORD(wParam) == BN_CLICKED) //5. 처음 버튼을 클릭했을 때,
	{
		//5.1 검색결과의 첫번째 위치로 이동한다.
		index = 0;
		SetProp(hWnd, "index", (HANDLE)index);

		//5.2 단어카드에서 쓴다.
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

	if (HIWORD(wParam) == BN_CLICKED) //6. 이전 버튼을 클릭했을 때,
	{
		//6.1 검색결과의 이전 위치로 이동한다.
		index = (Long)GetProp(hWnd, "index");
		index--;
		if (index < 0)
		{
			index = 0;
		}
		SetProp(hWnd, "index", (HANDLE)index);

		//6.2 단어카드에서 쓴다.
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

	if (HIWORD(wParam) == BN_CLICKED) //7. 다음 버튼을 클릭했을 때,
	{
		//7.1 검색결과의 다음 위치로 이동한다.
		index = (Long)GetProp(hWnd, "index");
		count = (Long)GetProp(hWnd, "count");

		index++;
		if (index >= count)
		{
			index = count - 1;
		}
		SetProp(hWnd, "index", (HANDLE)index);

		//7.2 단어카드에서 쓴다.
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

	if (HIWORD(wParam) == BN_CLICKED) //8. 마지막 버튼을 클릭했을 때,
	{
		//8.1 검색결과의 마지막 위치로 이동한다.
		count = (Long)GetProp(hWnd, "count");

		index = count - 1;
		SetProp(hWnd, "index", (HANDLE)index);

		//8.2 단어카드에서 쓴다.
		indexes = (WordCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)indexes[index]->word.example);
	}

	return TRUE;
}

BOOL FindingForm_OnSelectButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	HWND wordCardSetWindow;
	WordCard* (*indexes);
	Long index;
	WordCardSet* wordCardSet;
	WordCard* wordCardLink;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR buffer[2];
	TCHAR alphabet;
	TCHAR parentAlphabet;
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;
	Long arrayIndex;
	Long i = 0;
	HTREEITEM child;

	if (HIWORD(wParam) == BN_CLICKED) //9. 선택버튼을 클릭했을 때,
	{
		//9.1 단어카드집 윈도우를 찾는다.
		wordCardSetWindow = FindWindow("#32770", "단어카드집");

		//9.2 단어카드집 윈도우의 단어카드집에서 이동한다.
		indexes = (WordCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = (Long)GetProp(hWnd, "index");

		wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetWindow, GWLP_USERDATA);
		wordCardLink = WordCardSet_Move(wordCardSet, indexes[index]);

		//9.3 단어카드집 윈도우의 단어카드에서 쓴다.
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.spelling);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.wordClass);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.meaning);
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)wordCardLink->word.example);

		//9.4 단어카드집 윈도우의 트리뷰 컨트롤에서 알파벳 노드를 찾는다.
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

		//9.5 단어카드집 윈도우의 트리뷰 컨트롤에서 철자노드를 찾는다.
		indexCardSet = (IndexCardSet*)GetProp(wordCardSetWindow, "indexCardSet");
		indexCardLink = IndexCardSet_Find(indexCardSet, alphabet);
		arrayIndex = IndexCard_Find(indexCardLink, wordCardLink);

		child = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		while (i < arrayIndex && child != NULL)
		{
			child = SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		//9.6 단어카드집 윈도우의 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(wordCardSetWindow, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);

		//9.7 윈도우를 닫는다.
		if (indexes != NULL)
		{
			free(indexes);
		}
		RemoveProp(hWnd, "index");
		RemoveProp(hWnd, "count");

		EndDialog(hWnd, 0);
	}

	return TRUE;
}

BOOL FindingForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCard* (*indexes);

	//10.1 윈도우를 닫는다.
	indexes = (WordCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);

	if (indexes != NULL)
	{
		free(indexes);
	}

	RemoveProp(hWnd, "index");
	RemoveProp(hWnd, "count");

	EndDialog(hWnd, 0);

	return TRUE;
}
