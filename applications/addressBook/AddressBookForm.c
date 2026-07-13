#include "AddressBookForm.h"
#include "FindingForm.h"
#include "AddressBook.h"
#include "resource.h"

#include <winuser.h>
#include <commctrl.h>
#include <stdio.h>

#pragma warning(disable:4996)

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
	int response;

	response = DialogBox(hInstance, MAKEINTRESOURCE(IDD_ADDRESSBOOKFORM), NULL, AddressBookFormProc);
	 
	return response;
}

BOOL CALLBACK AddressBookFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
	case WM_INITDIALOG :
		ret = AddressBookForm_OnInitDialog(hWnd, wParam, lParam);
		break;
	case WM_CLOSE :
		ret = AddressBookForm_OnClose(hWnd, wParam, lParam);
		break;
	case WM_COMMAND :
		ret = AddressBookForm_OnCommand(hWnd, wParam, lParam);
		break;
	case WM_NOTIFY:
		ret = AddressBookForm_OnNotify(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

/*
* 명칭 : AddressBookForm_OnInitDialog
* 기능 : 윈도우가 생성되었을 때
* 입력 : hWnd, wParam, lParam
* 출력 : TRUE
*/
BOOL AddressBookForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	AddressBook* addressBook;
	LVCOLUMN column = { 0, };
	Long count;
	Long i = 0;
	LVITEM item = { 0, };
	TCHAR buffer[64];
	Personal personal;

	//1.1 주소록을 만든다.
	addressBook = (AddressBook*)malloc(sizeof(AddressBook));
	AddressBook_Create(addressBook, 10000);
	SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)addressBook);

	//1.2 주소록을 적재한다.
	count = Load(addressBook);

	//1.3 리스트뷰 컨트롤의 헤더를 만든다.
	column.mask = LVCF_WIDTH|LVCF_TEXT;
	column.cx = 50;
	column.pszText = "번호";
	SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_INSERTCOLUMN, (WPARAM)0, (LPARAM)&column);

	column.cx = 100;
	column.pszText = "성명";
	SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_INSERTCOLUMN, (WPARAM)1, (LPARAM)&column);

	column.cx = 300;
	column.pszText = "주소";
	SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_INSERTCOLUMN, (WPARAM)2, (LPARAM)&column);

	column.cx = 200;
	column.pszText = "전화번호";
	SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_INSERTCOLUMN, (WPARAM)3, (LPARAM)&column);

	column.cx = 250;
	column.pszText = "이메일주소";
	SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_INSERTCOLUMN, (WPARAM)4, (LPARAM)&column);

	SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETEXTENDEDLISTVIEWSTYLE, 0, LVS_EX_FULLROWSELECT);

	//1.4 적재된 횟수만큼 반복한다.
	item.mask = LVIF_TEXT;
	while (i < count)
	{
		item.iItem = i;
		item.iSubItem = 0;
		sprintf(buffer, "%d", i + 1);
		item.pszText = buffer;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_INSERTITEM, 0, (LPARAM)&item);

		item.iSubItem = 1;
		personal = AddressBook_GetAt(addressBook, i);
		item.pszText = personal.name;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

		item.iSubItem = 2;
		item.pszText = personal.address;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

		item.iSubItem = 3;
		item.pszText = personal.telephoneNumber;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

		item.iSubItem = 4;
		item.pszText = personal.emailAddress;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

		i++;
	}

	return TRUE;
}

/*
* 명칭 : AddressBookForm_OnClose
* 기능 : 닫기 버튼이 클릭되었을 때,
* 입력 : hWnd, wParam, lParam
* 출력 : TRUE
*/
BOOL AddressBookForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	AddressBook* addressBook;

	//8.1 주소록을 저장한다.
	addressBook = (AddressBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);

	if (addressBook != NULL)
	{
		Save(addressBook);

		//8.2 주소록을 지운다.
		AddressBook_Destroy(addressBook);
		free(addressBook);
	}

	//8.3 윈도우를 닫는다.
	EndDialog(hWnd, 0);

	return TRUE;
}

BOOL AddressBookForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (LOWORD(wParam))
	{
	case IDC_BUTTON_RECORD :
		ret = AddressBookForm_OnRecordButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_FIND:
		ret = AddressBookForm_OnFindButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_CORRECT:
		ret = AddressBookForm_OnCorrectButtonClicked(hWnd, wParam, lParam);
		break;	
	case IDC_BUTTON_ERASE:
		ret = AddressBookForm_OnEraseButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_ARRANGE:
		ret = AddressBookForm_OnArrangeButtonClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

/*
* 명칭 : AddressBookForm_OnRecordButtonClicked
* 기능 : 기재하기 버튼이 클릭되었을때,
* 입력 : hWnd, wParam, lParam
* 출력 : TRUE
*/
BOOL AddressBookForm_OnRecordButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	AddressBook* addressBook;
	Long index;
	LVITEM item = { 0, };
	TCHAR buffer[64];
	TCHAR name[16];
	TCHAR address[256];
	TCHAR telephoneNumber[16];
	TCHAR emailAddress[64];
	Personal personal;

	if (HIWORD(wParam) == BN_CLICKED)
	{
		//2.1 에디트 컨트롤에서 개인을 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_NAME), WM_GETTEXT, (WPARAM)16, (LPARAM)name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_GETTEXT, (WPARAM)256, (LPARAM)address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_GETTEXT, (WPARAM)16, (LPARAM)telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_GETTEXT, (WPARAM)64, (LPARAM)emailAddress);

		//2.2 주소록에서 기재한다.
		addressBook = (AddressBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = Record(addressBook, name, address, telephoneNumber, emailAddress);

		//2.3 리스트뷰 컨트롤에 항목을 추가한다.
		item.mask = LVIF_TEXT;
		item.iItem = index;

		item.iSubItem = 0;
		sprintf(buffer, "%ld", index + 1);
		item.pszText = buffer;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_INSERTITEM, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 1;
		personal = AddressBook_GetAt(addressBook, index);
		item.pszText = personal.name;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 2;
		item.pszText = personal.address;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 3;
		item.pszText = personal.telephoneNumber;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 4;
		item.pszText = personal.emailAddress;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);
	}

	return TRUE;
}

/*
* 명칭 : AddressBookForm_OnRecordButtonClicked
* 기능 : 기재하기 버튼이 클릭되었을때,
* 입력 : hWnd, wParam, lParam
* 출력 : TRUE
*/
BOOL AddressBookForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED)
	{
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_FINDINGFORM), NULL, FindingFormProc);
	}
	return TRUE;
}

/*
* 명칭 : AddressBookForm_OnCorrectButtonClicked
* 기능 : 고치기 버튼이 클릭되었을때,
* 입력 : hWnd, wParam, lParam
* 출력 : TRUE
*/
BOOL AddressBookForm_OnCorrectButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	AddressBook* addressBook;
	LVITEM item = { 0, };
	TCHAR address[256];
	TCHAR telephoneNumber[16];
	TCHAR emailAddress[64];
	Personal personal;

	if (HIWORD(wParam) == BN_CLICKED)
	{
		//5.1 리스트뷰 컨트롤에서 항목의 위치를 읽는다.
		index = SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_GETSELECTIONMARK, 0, 0);

		//5.2 에디트 컨트롤에서 주소, 전화번호, 이메일주소를 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_GETTEXT, (WPARAM)256, (LPARAM)address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_GETTEXT, (WPARAM)16, (LPARAM)telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_GETTEXT, (WPARAM)64, (LPARAM)emailAddress);

		//5.3 주소록에서 고친다.
		addressBook = (AddressBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = Correct(addressBook, index, address, telephoneNumber, emailAddress);

		//5.4 리스트뷰 컨트롤에서 항목을 고친다.
		item.mask = LVIF_TEXT;
		item.iItem = index;

		item.iSubItem = 2;
		personal = AddressBook_GetAt(addressBook, index);
		item.pszText = personal.address;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 3;
		item.pszText = personal.telephoneNumber;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 4;
		item.pszText = personal.emailAddress;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)index, (LPARAM)&item);
	}

	return TRUE;
}

/*
* 명칭 : AddressBookForm_OnEraseButtonClicked
* 기능 : 지우기 버튼이 클릭되었을때,
* 입력 : hWnd, wParam, lParam
* 출력 : TRUE
*/
BOOL AddressBookForm_OnEraseButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	AddressBook* addressBook;
	Long i;
	TCHAR buffer[64];
	LVITEM item = { 0, };

	if (HIWORD(wParam) == BN_CLICKED)
	{
		//6.1 리스트뷰 컨트롤에서 항목의 위치를 읽는다.
		index = SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_GETSELECTIONMARK, 0, 0);

		//6.2 주소록에서 지운다.
		addressBook = (AddressBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		Erase(addressBook, index);

		//6.3 리스트뷰 컨트롤에서 위치의 항목을 지운다.
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_DELETEITEM, (WPARAM)index, 0);

		//6.4 리스트뷰 컨트롤에서 위치부터 주소록 사용량까지 반복한다.
		i = index;
		item.mask = LVIF_TEXT;
		item.iSubItem = 0;

		while (i < addressBook->length)
		{
			item.iItem = i;
			sprintf(buffer, "%ld", i + 1);
			item.pszText = buffer;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

			i++;
		}
	}

	return TRUE;
}

/*
* 명칭 : AddressBookForm_OnArrangeButtonClicked
* 기능 : 지우기 버튼이 클릭되었을때,
* 입력 : hWnd, wParam, lParam
* 출력 : TRUE
*/
BOOL AddressBookForm_OnArrangeButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	AddressBook* addressBook;
	Long i = 0;
	LVITEM item = { 0, };
	TCHAR buffer[64];
	Personal personal;

	if (HIWORD(wParam) == BN_CLICKED)
	{
		//7.1 주소록에서 정리한다.
		addressBook = (AddressBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		Arrange(addressBook);

		//7.2 리스트뷰에서 항목들을 모두 지운다.
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_DELETEALLITEMS, 0, 0);

		//7.3 주소록.사용량만큼 반복한다. 7.3.1 리스트뷰에서 항목을 추가한다.
		item.mask = LVIF_TEXT;

		while (i < addressBook->length)
		{
			item.iItem = i;

			item.iSubItem = 0;
			sprintf(buffer, "%ld", i + 1);
			item.pszText = buffer;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_INSERTITEM, (WPARAM)i, (LPARAM)&item);

			item.iSubItem = 1;
			personal = AddressBook_GetAt(addressBook, i);
			item.pszText = personal.name;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

			item.iSubItem = 2;
			item.pszText = personal.address;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

			item.iSubItem = 3;
			item.pszText = personal.telephoneNumber;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

			item.iSubItem = 4;
			item.pszText = personal.emailAddress;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_SETITEMTEXT, (WPARAM)i, (LPARAM)&item);

			i++;
		}
	}

	return TRUE;
}

BOOL AddressBookForm_OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (((NMHDR *)lParam)->idFrom)
	{
	case IDC_LIST_PERSONALS :
		ret = AddressBookForm_OnListViewItemDoubleClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

/*
* 명칭 : AddressBookForm_OnListViewItemDoubleClicked
* 기능 : 리스트뷰 컨트롤에서 항목이 더블클릭되었을때,
* 입력 : hWnd, wParam, lParam
* 출력 : TRUE
*/
BOOL AddressBookForm_OnListViewItemDoubleClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	LVITEM item = { 0, };
	TCHAR name[16];
	TCHAR address[256];
	TCHAR telephoneNumber[16];
	TCHAR emailAddress[64];

	if (((LPNMHDR)lParam)->code == NM_DBLCLK)
	{
		//4.1 리스트뷰 컨트롤에서 항목 위치를 읽는다.
		index = SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_GETSELECTIONMARK, 0, 0);

		//4.2 리스트뷰 컨트롤에서 항목의 성명, 주소, 전화번호, 이메일주소를 읽는다.
		item.mask = LVIF_TEXT;
		item.iItem = index;

		item.iSubItem = 1;
		item.cchTextMax = 16;
		item.pszText = name;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_GETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 2;
		item.cchTextMax = 256;
		item.pszText = address;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_GETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 3;
		item.cchTextMax = 16;
		item.pszText = telephoneNumber;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_GETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		item.iSubItem = 4;
		item.cchTextMax = 64;
		item.pszText = emailAddress;
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_GETITEMTEXT, (WPARAM)index, (LPARAM)&item);

		//4.3 에디트 컨트롤에서 개인을 적는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_NAME), WM_SETTEXT, 0, (LPARAM)name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)emailAddress);
	}

	return TRUE;
}
