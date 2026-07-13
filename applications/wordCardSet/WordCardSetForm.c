#include "WordCardSetForm.h"
#include "TakingInForm.h"
#include "FindingForm.h"
#include "TakingOutForm.h"
#include "WordCardSet.h"
#include "resource.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <WinUser.h>

#pragma warning(disable:4996)

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow){
	int response;

	response = DialogBox(hInstance, MAKEINTRESOURCE(IDD_WORDCARDSETFORM), NULL, WordCardSetFormProc);

	return response;
}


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
	case WM_CLOSE:
		ret = WordCardSetForm_OnClose(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}


BOOL WordCardSetForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	Long count;
	WordCard* index;

	//1.1 단어카드집을 만든다.
	wordCardSet = (WordCardSet*)malloc(sizeof(WordCardSet));
	WordCardSet_Create(wordCardSet);
	SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)wordCardSet);

	//1.2 단어카드집에서 적재한다.
	count = Load(wordCardSet);

	//1.3 단어카드가 있으면, 단어카드 정적 컨트롤에서 쓴다.
	if (count > 0)
	{
		index = WordCardSet_First(wordCardSet);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)index->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)index->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)index->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)index->word.example);
	}

	return 0;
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
#if 0
	case IDC_BUTTON_ARRANGE:
		ret = WordCardSetForm_OnArrangeButtonClicked(hWnd, wParam, lParam);
		break;
#endif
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
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL WordCardSetForm_OnTakeInButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED) //2. 끼우기 버튼이 클릭되었을 때,
	{
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_TAKINGINFORM), NULL, TakingInFormProc);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED) //3. 찾기 버튼이 클릭되었을 때,
	{
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_FINDINGFORM), NULL, FindingFormProc);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnTakeOutButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED) //4. 꺼내기 버튼이 클릭되었을 때,
	{
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_TAKINGOUTFORM), NULL, TakingOutFormProc);
	}

	return TRUE;
}
#if 0
BOOL WordCardSetForm_OnArrangeButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	WordCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //5. 정리하기 버튼을 클릭했을 때,
	{
		//5.1 단어카드집에서 정리한다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		Arrange(wordCardSet);

		//5.2 단어카드집에서 첫번째 위치로 이동한다.
		index = First(wordCardSet);

		//5.3 단어카드 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)index->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)index->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)index->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)index->word.example);
	}

	return TRUE;
}
#endif
BOOL WordCardSetForm_OnFirstButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	WordCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //6. 처음 버튼을 클릭했을 때,
	{
		//6.1 단어카드집에서 첫번째 위치로 이동한다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = WordCardSet_First(wordCardSet);

		//6.2 단어카드 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)index->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)index->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)index->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)index->word.example);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnPreviousButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	WordCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //7. 이전 버튼을 클릭했을 때,
	{
		//7.1 단어카드집에서 이전 위치로 이동한다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = WordCardSet_Previous(wordCardSet);

		//7.2 단어카드 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)index->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)index->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)index->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)index->word.example);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnNextButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	WordCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //8. 처음 버튼을 클릭했을 때,
	{
		//8.1 단어카드집에서 다음 위치로 이동한다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = WordCardSet_Next(wordCardSet);

		//8.2 단어카드 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)index->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)index->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)index->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)index->word.example);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnLastButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;
	WordCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //9. 마지막 버튼을 클릭했을 때,
	{
		//9.1 단어카드집에서 마지막 위치로 이동한다.
		wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = WordCardSet_Last(wordCardSet);

		//9.2 단어카드 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)index->word.spelling);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_WORDCLASS), WM_SETTEXT, 0, (LPARAM)index->word.wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)index->word.meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)index->word.example);
	}

	return TRUE;
}

BOOL WordCardSetForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	WordCardSet* wordCardSet;

	//10.1 단어카드집에서 저장한다.
	wordCardSet = (WordCardSet*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
	if (wordCardSet != NULL)
	{
		Save(wordCardSet);

		//10.2 단어카드집을 지운다.
		WordCardSet_Destroy(wordCardSet);
		free(wordCardSet);
	}

	//10.3 윈도우를 닫는다.
	EndDialog(hWnd, 0);

	return TRUE;
}