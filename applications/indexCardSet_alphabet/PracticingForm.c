#include "PracticingForm.h"
#include "WordCardSet.h"
#include "resource.h"

#include <WinUser.h>
#include <String.h>
#include <stdio.h>

#pragma warning(disable:4996)

BOOL CALLBACK PracticingFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
	case WM_INITDIALOG:
		ret = PracticingForm_OnInitDialog(hWnd, wParam, lParam);
		break;
	case WM_COMMAND:
		ret = PracticingForm_OnCommand(hWnd, wParam, lParam);
		break;
	case WM_CLOSE:
		ret = PracticingForm_OnClose(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL PracticingForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (LOWORD(wParam))
	{
	case IDC_BUTTON_SUBMIT:
		ret = PracticingForm_OnSubmitButtonClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL PracticingForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	HWND wordCardSetWindow;
	WordCardSet* wordCardSet;
	WordCard* wordCardLink;
	TCHAR example[256];
	Long try = 3;

	//1.0 남은 시도횟수를 설정한다.
	SetProp(hWnd, "try", (HANDLE)try);

	//1.1 단어카드집 윈도우를 찾는다.
	wordCardSetWindow = FindWindow("#32770", "단어카드집");

	//1.2 단어카드집 윈도우의 단어카드집에서 랜덤으로 고른다.
	wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetWindow, GWLP_USERDATA);
	wordCardLink = PickRandom(wordCardSet);
	SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)wordCardLink);

	//1.3 단어카드집 윈도우의 단어카드집에서 강조된 예문을 만든다.
	ConvertExample(wordCardSet, wordCardLink, example);

	//1.4 예문을 쓴다.
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)example);

	return FALSE;
}

BOOL PracticingForm_OnSubmitButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR answer[32];
	WordCard* wordCardLink;
	HWND wordCardSetWindow;
	WordCardSet* wordCardSet;
	TCHAR example[256];
	Long try;
	TCHAR buffer[64];

	if (HIWORD(wParam) == BN_CLICKED) //2. 제출 버튼을 클릭했을 때,
	{
		//2.1 답을 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ANSWER), WM_GETTEXT, (WPARAM)32, (LPARAM)answer);

		//2.2 정답이면,
		wordCardLink = (WordCard*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		if (strcmp(answer, wordCardLink->word.meaning) == 0)
		{
			//2.2.1 메시지 박스를 출력한다.
			MessageBox(hWnd, "정답입니다!", "알림", MB_OK);

			//2.2.2 단어카드집 윈도우를 찾는다.
			wordCardSetWindow = FindWindow("#32770", "단어카드집");

			//2.2.3 단어카드집 윈도우의 단어카드집에서 랜덤으로 집는다.
			wordCardSet = (WordCardSet*)GetWindowLongPtr(wordCardSetWindow, GWLP_USERDATA);
			wordCardLink = PickRandom(wordCardSet);
			SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)wordCardLink);

			//2.2.4 단어카드집 윈도우의 단어카드집에서 강조된 예문을 만든다.
			ConvertExample(wordCardSet, wordCardLink, example);

			//2.2.5 예문을 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)example);

			//2.2.6 시도횟수를 초기화한다.
			try = 3;
			SetProp(hWnd, "try", (HANDLE)try);
		}
		else //2.3 오답이면,
		{
			//2.3.1 시도횟수를 차감한다.
			try = (Long)GetProp(hWnd, "try");
			try--;
			SetProp(hWnd, "try", (HANDLE)try);

			//2.3.2 시도횟수가 남았으면,
			if (try >= 0)
			{
				//2.3.2.1 메시지 박스를 출력한다.
				sprintf(buffer, "오답입니다. 남은 시도횟수 : %ld", try);
				MessageBox(hWnd, buffer, "알림", MB_OK);
			}
			else //2.3.3 시도횟수가 남지 않았으면,
			{
				//2.3.3.1 메시지 박스를 출력한다.
				sprintf(buffer, "정답은 [ %s ] 였습니다.", wordCardLink->word.meaning);
				MessageBox(hWnd, buffer, "알림", MB_OK);
			}
		}

		//2.4 답을 공란으로 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ANSWER), WM_SETTEXT, 0, (LPARAM)"");
		SetFocus(GetDlgItem(hWnd, IDC_EDIT_ANSWER));
	}

	return TRUE;
}

BOOL PracticingForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	
	//3.1 윈도우를 닫는다.
	RemoveProp(hWnd, "try");
	EndDialog(hWnd, 0);

	return TRUE;
}