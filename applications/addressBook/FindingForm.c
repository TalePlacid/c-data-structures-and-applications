//FindingForm.c

#include "FindingForm.h"
#include "AddressBook.h"
#include "resource.h"
#include <CommCtrl.h>
#include <WinUser.h>
#include <stdio.h>

#pragma warning(disable:4996)

BOOL CALLBACK FindingFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam){
	BOOL ret;

	switch (message)
	{
	case WM_INITDIALOG :
		ret = FindingForm_OnInitDialog(hWnd, wParam, lParam);
		break;
	case WM_CLOSE:
		ret = FindingForm_OnClose(hWnd, wParam, lParam);
		break;
	case WM_COMMAND:
		ret = FindingForm_OnCommand(hWnd, wParam, lParam);
		break;
	case WM_NOTIFY:
		ret = FindingForm_OnNotify(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}


/*
	명칭: FindingForm_OnInitDialog
	기능: 윈도우가 생성될 때,
	입력: hWnd, wParam, lParam
	출력: TRUE
*/
BOOL FindingForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	LVCOLUMN column = { 0, };

	//1.1 리스트뷰 컨트롤의 헤더를 만든다.
	column.mask = LVCF_TEXT | LVCF_WIDTH;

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

	return TRUE;
}

/*
	명칭: FindingForm_OnClose
	기능: 닫기 버튼을 눌렀을 때,
	입력: hWnd, wParam, lParam
	출력: TRUE
*/
BOOL FindingForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long(*indexes);

	//4.1 찾기 윈도우를 닫는다.
	indexes = (Long(*))GetWindowLongPtr(hWnd, GWLP_USERDATA);

	if (indexes != NULL)
	{
		free(indexes);
	}

	EndDialog(hWnd, 0);

	return TRUE;
}

BOOL FindingForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (LOWORD(wParam))
	{
	case IDC_BUTTON_FINDINGFORM_FIND :
		ret = FindingForm_OnFindButtonClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}
}

/*
	명칭: FindingForm_OnFindButtonClicked
	기능: 찾기 버튼이 클릭되었을 때,
	입력: hWnd, wParam, lParam
	출력: TRUE
*/
BOOL FindingForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR name[16];
	HWND addressBookFormWindow;
	AddressBook* addressBook;
	Long(*indexes);
	Long count;
	Long i = 0;
	LVITEM item = { 0, };
	TCHAR buffer[64];
	Personal personal;

	if (HIWORD(wParam) == BN_CLICKED)
	{
		//2.1 성명을 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_NAME), WM_GETTEXT, (WPARAM)16, (LPARAM)name);

		//2.2 주소록 윈도우를 찾는다.
		addressBookFormWindow = FindWindow("#32770", "주소록");

		//2.3 주소록 윈도우의 주소록에서 찾는다.
		addressBook = (AddressBook*)GetWindowLongPtr(addressBookFormWindow, GWLP_USERDATA);
		indexes = (Long(*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		if (indexes != NULL)
		{
			free(indexes);
			indexes = NULL;
		}
		Find(addressBook, name, &indexes, &count);
		SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)indexes);

		//2.4 리스트뷰 컨트롤에서 모든 항목을 지운다.
		SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_DELETEALLITEMS, 0, 0);

		//2.5 개수만큼 반복한다. 2.5.1 리스트뷰 컨트롤에서 항목을 추가한다.
		item.mask = LVIF_TEXT;
		while (i < count)
		{
			item.iItem = i;
			item.iSubItem = 0;
			sprintf(buffer, "%ld", i + 1);
			item.pszText = buffer;
			SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_INSERTITEM, 0, (LPARAM)&item);

			item.iSubItem = 1;
			personal = AddressBook_GetAt(addressBook, indexes[i]);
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

BOOL FindingForm_OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (((NMHDR*)lParam)->idFrom)
	{
	case IDC_LIST_PERSONALS :
		ret = FindingForm_OnListViewItemDoubleClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return TRUE;
}


/*
	명칭: FindingForm_OnListViewItemDoubleClicked
	기능: 리스트뷰 항목이 더블클릭되었을 때,
	입력: hWnd, wParam, lParam
	출력: TRUE
*/
BOOL FindingForm_OnListViewItemDoubleClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	Long index;
	LVITEM item = { 0, };
	TCHAR name[16];
	TCHAR address[256];
	TCHAR telephoneNumber[16];
	TCHAR emailAddress[64];
	HWND addressBookFormWindow;
	Long(*indexes);
	Long previousIndex;

	if (((LPNMHDR)lParam)->code == NM_DBLCLK)
	{
		//3.1 리스트뷰 컨트롤에서 항목의 위치를 읽는다.
		index = SendMessage(GetDlgItem(hWnd, IDC_LIST_PERSONALS), LVM_GETSELECTIONMARK, 0, 0);

		//3.2 리스트뷰 컨트롤에서 항목의 성명, 주소, 전화번호, 이메일주소를 읽는다.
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

		//3.3 주소록 윈도우를 찾는다.
		addressBookFormWindow = FindWindow("#32770", "주소록");

		//3.4 주소록 윈도우에서 위치에 해당하는 항목을 선택한다.
		indexes = (Long(*))GetWindowLongPtr(hWnd, GWLP_USERDATA);

		//이전에 선택된 항목이 있다면, 선택표시를 지운다.
		previousIndex = SendMessage(GetDlgItem(addressBookFormWindow, IDC_LIST_PERSONALS), LVM_GETSELECTIONMARK, 0, 0);
	
		if (previousIndex != -1)
		{
			SetFocus(GetDlgItem(addressBookFormWindow, IDC_LIST_PERSONALS));
			item.mask = LVIF_STATE;
			item.iItem = previousIndex;
			item.state = 0;
			item.stateMask = LVIS_FOCUSED | LVIS_SELECTED;
			SendMessage(GetDlgItem(addressBookFormWindow, IDC_LIST_PERSONALS), LVM_SETITEMSTATE, (WPARAM)previousIndex, (LPARAM)&item);
		}

		//선택표시
		SendMessage(GetDlgItem(addressBookFormWindow, IDC_LIST_PERSONALS), LVM_SETSELECTIONMARK, 0, indexes[index]);

		SetFocus(GetDlgItem(addressBookFormWindow, IDC_LIST_PERSONALS));
		item.mask = LVIF_STATE;
		item.iItem = indexes[index];
		item.state = LVIS_FOCUSED | LVIS_SELECTED;
		item.stateMask = LVIS_FOCUSED | LVIS_SELECTED;
		SendMessage(GetDlgItem(addressBookFormWindow, IDC_LIST_PERSONALS), LVM_SETITEMSTATE, (WPARAM)indexes[index], (LPARAM)&item);

		//3.5 주소록 윈도우에서 성명, 주소, 전화번호, 이메일주소를 쓴다.
		SendMessage(GetDlgItem(addressBookFormWindow, IDC_EDIT_NAME), WM_SETTEXT, 0, (LPARAM)name);
		SendMessage(GetDlgItem(addressBookFormWindow, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)address);
		SendMessage(GetDlgItem(addressBookFormWindow, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)telephoneNumber);
		SendMessage(GetDlgItem(addressBookFormWindow, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)emailAddress);

		//3.6 찾기 윈도우를 닫는다.
		if (indexes != NULL)
		{
			free(indexes);
		}
		EndDialog(hWnd, 0);
	}

	return TRUE;
}