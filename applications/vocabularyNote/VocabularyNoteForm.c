#include "VocabularyNoteForm.h"
#include "FindingForm.h"
#include "VocabularyNote.h"
#include "resource.h"

#include <WinUser.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>

#pragma warning(disable:4996)

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCMd) {
	int response;

	response = DialogBox(hInstance, MAKEINTRESOURCE(IDD_VOCABULARYNOTEFORM), NULL, VocabularyNoteFormProc);

	return response;
}

BOOL CALLBACK VocabularyNoteFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
	case WM_INITDIALOG :
		ret = VocabularyNoteForm_OnInitDialog(hWnd, wParam, lParam);
		break;
	case WM_CLOSE:
		ret = VocabularyNoteForm_OnClose(hWnd, wParam, lParam);
		break;
	case WM_COMMAND:
		ret = VocabularyNoteForm_OnCommand(hWnd, wParam, lParam);
		break;
	case WM_NOTIFY:
		ret = VocabularyNoteForm_OnNotify(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL VocabularyNoteForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (LOWORD(wParam))
	{
	case IDC_BUTTON_RECORD :
		ret = VocabularyNoteForm_OnRecordButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_FIND:
		ret = VocabularyNoteForm_OnFindButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_CORRECT :
		ret = VocabularyNoteForm_OnCorrectButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_ERASE :
		ret = VocabularyNoteForm_OnEraseButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_ARRANGE:
		ret = VocabularyNoteForm_OnArrangeButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_EDIT_SPELLING:
		ret = VocabularyNoteForm_OnSpellingEditFocusKilled(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}
	
	return ret;
}

BOOL VocabularyNoteForm_OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (((LPNMHDR)lParam)->idFrom)
	{
	case IDC_LIST_WORDS :
		ret = VocabularyNoteForm_OnListViewItemDoubleClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return TRUE;
}

//1. 윈도우가 생성될 때,
BOOL VocabularyNoteForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	VocabularyNote* vocabularyNote;
	Long count;
	TCHAR buffer[64];
	LVCOLUMN column = { 0, };
	Long i;
	LVITEM item = { 0, };
	TCHAR wordClasses[][8] = { "명사", "대명사", "동사", "형용사", "부사", "접속사", "전치사", "감탄사" };
	Word word;

	//1.1 단어장을 만든다.
	vocabularyNote = (VocabularyNote*)malloc(sizeof(VocabularyNote));
	SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)vocabularyNote);
	VocabularyNote_Create(vocabularyNote, 10000);

	//1.2 단어장에서 적재한다.
	count = Load(vocabularyNote);

	//1.3 콤보박스 컨트롤에서 항목들을 추가한다.
	for ( i = 0;  i < sizeof(wordClasses)/sizeof(wordClasses[0]);  i++)
	{
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_WORDCLASS), CB_ADDSTRING, 0, (LPARAM)wordClasses[i]);
	}

	//1.4 콤보박스 컨트롤에서 기본항목(명사)를 설정한다.
	SendMessage(GetDlgItem(hWnd, IDC_COMBO_WORDCLASS), WM_SETTEXT, 0, (LPARAM)"명사");

	//1.5 리스트뷰 컨트롤에서 헤더를 만든다.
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

	//1.6 적재된 개수만큼 반복한다. 1.6.1 리스트뷰 컨트롤에서 항목을 추가한다.
	item.mask = LVIF_TEXT;
	i = 0;
	while (i < count)
	{
		item.iItem = i;

		item.iSubItem = 0;
		sprintf(buffer, "%ld", i + 1);
		item.pszText = buffer;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_INSERTITEM, 0, (LPARAM)&item);


		item.iSubItem = 1;
		word = VocabularyNote_GetAt(vocabularyNote, i);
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

	//1.7 리스트뷰 컨트롤의 확장스타일을 설정한다.
	SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETEXTENDEDLISTVIEWSTYLE, 0, LVS_EX_FULLROWSELECT);

	return TRUE;
}

//2. 기재하기 버튼이 클릭되었을 때,
BOOL VocabularyNoteForm_OnRecordButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR spelling[32];
	TCHAR wordClass[8];
	TCHAR meaning[32];
	TCHAR example[256];
	TCHAR buffer[64];
	VocabularyNote* vocabularyNote;
	Long index;
	LVITEM item = { 0, };
	Word word;
	
	if (HIWORD(wParam) == BN_CLICKED)
	{
		//2.1 철자, 품사, 뜻, 예문을 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_GETTEXT, (WPARAM)32, (LPARAM)spelling);
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_WORDCLASS), WM_GETTEXT, (WPARAM)8, (LPARAM)wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_GETTEXT, (WPARAM)32, (LPARAM)meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_GETTEXT, (WPARAM)256, (LPARAM)example);

		//2.2 단어장에서 기재한다.
		vocabularyNote = (VocabularyNote*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = Record(vocabularyNote, spelling, wordClass, meaning, example);
		
		//2.3 리스트뷰 컨트롤에서 항목을 추가한다.
		item.mask = LVIF_TEXT;
		item.iItem = index;

		item.iSubItem = 0;
		sprintf(buffer, "%ld", index + 1);
		item.pszText = buffer;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_INSERTITEM, 0, (LPARAM)&item);

		item.iSubItem = 1;
		word = VocabularyNote_GetAt(vocabularyNote, index);
		item.pszText = word.spelling;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 2;
		item.pszText = word.wordClass;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 3;
		item.pszText = word.meaning;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 4;
		item.pszText = word.example;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);
	}

	return TRUE;
}

//3. 찾기 버튼이 클릭되었을 때,
BOOL VocabularyNoteForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED)
	{
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_FINDINGFORM), NULL, FindingFormProc);
	}
	
	return TRUE;
}

//4. 리스트뷰 컨트롤에서 항목을 더블클릭했을 때,
BOOL VocabularyNoteForm_OnListViewItemDoubleClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	TCHAR spelling[32];
	TCHAR wordClass[8];
	TCHAR meaning[32];
	TCHAR example[256];
	LVITEM item = { 0, };

	if (((LPNMHDR)lParam)->code == NM_DBLCLK)
	{
		//4.1 리스트뷰 컨트롤에서 위치를 읽는다.
		index = SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_GETSELECTIONMARK, 0, 0);

		//4.2 리스트뷰 컨트롤에서 항목을 읽는다.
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

		//4.3 철자, 품사, 뜻, 예문에 적는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_SETTEXT, 0, (LPARAM)spelling);
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_WORDCLASS), WM_SETTEXT, 0, (LPARAM)wordClass);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_SETTEXT, 0, (LPARAM)meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_SETTEXT, 0, (LPARAM)example);
	}

	return TRUE;
}

//5. 고치기 버튼이 클릭되었을 때,
BOOL VocabularyNoteForm_OnCorrectButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	TCHAR meaning[32];
	TCHAR example[256];
	VocabularyNote* vocabularyNote;
	LVITEM item = { 0, };
	Word word;

	if (HIWORD(wParam) == BN_CLICKED)
	{
		//5.1 리스트뷰 컨트롤에서 선택된 위치를 읽는다.
		index = SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_GETSELECTIONMARK, 0, 0);

		//5.2 뜻, 예문을 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_MEANING), WM_GETTEXT, (WPARAM)32, (LPARAM)meaning);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EXAMPLE), WM_GETTEXT, (WPARAM)256, (LPARAM)example);

		//5.3 단어장에서 고친다.
		vocabularyNote = (VocabularyNote*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = Correct(vocabularyNote, index, meaning, example);

		//5.4 리스트뷰 컨트롤에서 고친다.
		item.mask = LVIF_TEXT;
		item.iItem = index;

		item.iSubItem = 3;
		word = VocabularyNote_GetAt(vocabularyNote, index);
		item.pszText = word.meaning;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 4;
		item.pszText = word.example;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);
	}

	return TRUE;
}

//6. 지우기 버튼이 클릭되었을 때,
BOOL VocabularyNoteForm_OnEraseButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	VocabularyNote* vocabularyNote;
	LVITEM item = { 0, };
	Long i;
	TCHAR buffer[64];

	if (HIWORD(wParam) == BN_CLICKED)
	{
		//6.1 리스트뷰 컨트롤에서 선택된 위치를 읽는다.
		index = SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_GETSELECTIONMARK, 0, 0);

		//6.2 단어장에서 지운다.
		vocabularyNote = (VocabularyNote*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		Erase(vocabularyNote, index);

		//6.3 리스트뷰 컨트롤에서 지운다.
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_DELETEITEM, (WPARAM)index, 0);

		//6.4 리스트뷰 컨트롤에서 위치부터 단어장.사용량까지 반복한다. 6.4.1 리스트뷰 컨트롤에서 번호를 고친다.
		item.mask = LVIF_TEXT;
		item.iSubItem = 0;
		i = index;
		while (i < vocabularyNote->length)
		{
			item.iItem = i;
			sprintf(buffer, "%ld", i + 1);
			item.pszText = buffer;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

			i++;
		}
	}

	return TRUE;
}

//7. 정리하기 버튼이 클릭되었을 때,
BOOL VocabularyNoteForm_OnArrangeButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	VocabularyNote* vocabularyNote;
	Long i = 0;
	LVITEM item = { 0, };
	TCHAR buffer[64];
	Word word;

	if (HIWORD(wParam) == BN_CLICKED)
	{
		//7.1 단어장에서 정리한다.
		vocabularyNote = (VocabularyNote*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		Arrange(vocabularyNote);

		//7.2 리스트뷰 컨트롤에서 모든 항목을 지운다.
		SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_DELETEALLITEMS, 0, 0);

		//7.3 단어장.사용량만큼 반복한다.
		item.mask = LVIF_TEXT;
		while (i < vocabularyNote->length)
		{
			item.iItem = i;

			item.iSubItem = 0;
			sprintf(buffer, "%ld", i + 1);
			item.pszText = buffer;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_WORDS), LVM_INSERTITEM, 0, (LPARAM)&item);


			item.iSubItem = 1;
			word = VocabularyNote_GetAt(vocabularyNote, i);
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

	return 0;
}


//8. 닫기 버튼이 클릭되었을 때,
BOOL VocabularyNoteForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	VocabularyNote* vocabularyNote;

	//8.1 단어장을 저장한다.
	vocabularyNote = (VocabularyNote*)GetWindowLongPtr(hWnd, GWLP_USERDATA);

	if (vocabularyNote != NULL)
	{
		Save(vocabularyNote);

		//8.2 단어장을 지운다.
		VocabularyNote_Destroy(vocabularyNote);
		free(vocabularyNote);
	}

	//8.3 윈도우를 닫는다.
	EndDialog(hWnd, 0);

	return TRUE;
}

//9.철자 에디트 컨트롤에서 포커스를 잃었을 때,
BOOL VocabularyNoteForm_OnSpellingEditFocusKilled(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR spelling[32];
	VocabularyNote* vocabularyNote;
	Long(*indexes)=NULL;
	Long count=0;
	TCHAR(*buffer) = NULL;
	TCHAR line[512];
	Long i = 0;
	Word word;

	if (HIWORD(wParam) == EN_KILLFOCUS)
	{
		//9.1 철자를 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_SPELLING), WM_GETTEXT, (WPARAM)32, (LPARAM)spelling);

		//9.2 단어장에서 철자로 찾는다.
		vocabularyNote = (VocabularyNote*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		if (vocabularyNote->length > 0)
		{
			FindBySpelling(vocabularyNote, spelling, &indexes, &count);
		}

		//9.3 개수만큼 반복한다. //9.3.1 메시지박스에 들어갈 문자열을 만든다.
		if (count > 0)
		{
			buffer = calloc(count * 512, sizeof(TCHAR));
			buffer[0] = '\0';
		}

		while (i < count)
		{
			word = VocabularyNote_GetAt(vocabularyNote, indexes[i]);
			sprintf(line, "%ld. %s, %s, %s, %s\n", i + 1, word.spelling, word.wordClass, word.meaning, word.example);
			strcat(buffer, line);
			i++;
		}

		//9.4 메시지박스로 출력한다.
		if (count > 0)
		{
			MessageBox(hWnd, buffer, "이미 있는 단어들", MB_OK);
		}

		if (indexes != NULL)
		{
			free(indexes);
		}

		if (buffer != NULL)
		{
			free(buffer);
		}
	}

	return TRUE;
}
