#include "FindingForm.h"
#include "BusinessCardBook.h"
#include "IndexCardSet.h"
#include "IndexCard.h"
#include "resource.h"

#include <WinUser.h>
#include <string.h>
#include <CommCtrl.h>

#pragma warning(disable:4996)

BOOL CALLBACK FindingFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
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


BOOL FindingForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR name[16];
	HWND businessCardBookWindow;
	BusinessCardBook* businessCardBook;
	BusinessCard* (*indexes);
	Long count;
	Long index;

	if (HIWORD(wParam) == BN_CLICKED) //1. 찾기 버튼을 클릭했을 때,
	{
		//1.1 성명 에디트 컨트롤에서 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_NAME), WM_GETTEXT, (WPARAM)16, (LPARAM)name);

		//1.2 명함철 윈도우를 찾는다.
		businessCardBookWindow = FindWindow("#32770", "명함철");

		//1.3 명함철 윈도우의 명함철에서 찾는다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(businessCardBookWindow, GWLP_USERDATA);
		indexes = (BusinessCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		
		if (indexes != NULL)
		{
			free(indexes);
			indexes = NULL;
		}

		Find(businessCardBook, name, &indexes, &count);
		SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)indexes);
		SetProp(hWnd, "count", (HANDLE)count);

		//1.4 찾았으면,
		if (count > 0)
		{
			//1.4.1 검색결과의 첫번째 위치로 이동한다.
			index = 0;
			SetProp(hWnd, "index", (HANDLE)index);

			//1.4.2 명함을 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.name);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.position);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.cellphoneNumber);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.emailAddress);

			SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.name);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.address);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.telephoneNumber);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.faxNumber);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.url);
		}
		else //1.5 찾지 못했으면,
		{
			//1.5.1 명함을 공백으로 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)"");

			SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)"");
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)"");
		}
	}

	return TRUE;
}

BOOL FindingForm_OnFirstButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCard* (*indexes);
	Long index;

	if (HIWORD(wParam) == BN_CLICKED) //2. 처음 버튼을 클릭했을 때,
	{
		//2.1 검색결과의 첫번째 위치로 이동한다.
		indexes = (BusinessCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = 0;
		SetProp(hWnd, "index", (HANDLE)index);

		//2.2 명함을 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.url);
	}

	return TRUE;
}

BOOL FindingForm_OnPreviousButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCard* (*indexes);
	Long index;

	if (HIWORD(wParam) == BN_CLICKED) //3. 이전 버튼을 클릭했을 때,
	{
		//3.1 검색결과의 이전 위치로 이동한다.
		index = (Long)GetProp(hWnd, "index");

		index--;

		if (index < 0)
		{
			index = 0;
		}

		SetProp(hWnd, "index", (HANDLE)index);

		//3.2 명함을 쓴다.
		indexes = (BusinessCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.url);
	}

	return TRUE;
}

BOOL FindingForm_OnNextButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCard* (*indexes);
	Long index;
	Long count;

	if (HIWORD(wParam) == BN_CLICKED) //4. 다음 버튼을 클릭했을 때,
	{
		//4.1 검색결과의 다음 위치로 이동한다.
		index = (Long)GetProp(hWnd, "index");

		index++;

		count = (Long)GetProp(hWnd, "count");
		if (index >= count)
		{
			index = count - 1;
		}

		SetProp(hWnd, "index", (HANDLE)index);

		//4.2 명함을 쓴다.
		indexes = (BusinessCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.url);
	}

	return TRUE;
}

BOOL FindingForm_OnLastButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCard* (*indexes);
	Long index;
	Long count;

	if (HIWORD(wParam) == BN_CLICKED) //5. 마지막 버튼을 클릭했을 때,
	{
		//5.1 검색결과의 마지막 위치로 이동한다.
		count = (Long)GetProp(hWnd, "count");

		index = count - 1;

		SetProp(hWnd, "index", (HANDLE)index);

		//5.2 명함을 쓴다.
		indexes = (BusinessCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)indexes[index]->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)indexes[index]->company.url);
	}

	return TRUE;
}

BOOL FindingForm_OnSelectButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	HWND businessCardBookWindow;
	BusinessCardBook* businessCardBook;
	IndexCardSet* indexCardSet;
	Long index;
	BusinessCard* (*indexes);
	BusinessCard* businessCardLink;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR companyName[32];
	HTREEITEM child;
	Long arrayIndex;
	Long i = 0;
	IndexCard* indexCardLink;

	if (HIWORD(wParam) == BN_CLICKED) //6. 선택버튼을 클릭했을 때,
	{
		//6.1 명함철 윈도우를 찾는다.
		businessCardBookWindow = FindWindow("#32770", "명함철");

		//6.2 명함철 윈도우의 명함철에서 이동한다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(businessCardBookWindow, GWLP_USERDATA);
		indexes = (BusinessCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = (Long)GetProp(hWnd, "index");
		businessCardLink = BusinessCardBook_Move(businessCardBook, indexes[index]);

		//6.3 명함철 윈도우의 명함을 쓴다.
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.position);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.cellphoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.emailAddress);

		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.address);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.telephoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.faxNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.url);

		//6.4 명함철 윈도우의 트리뷰 컨트롤에서 선택한다.
		root = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);

		parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = companyName;
		item.cchTextMax = 32;
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

		while (parent != NULL && strcmp(companyName, businessCardLink->company.name) != 0)
		{
			parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		}

		indexCardSet = (IndexCardSet*)GetProp(businessCardBookWindow, "indexCardSet");
		indexCardLink = IndexCardSet_Find(indexCardSet, businessCardLink->company.name);
		arrayIndex = IndexCard_Find(indexCardLink, businessCardLink);

		child = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);
		while (i < arrayIndex && child != NULL)
		{
			child = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		SetFocus(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);

		//6.5 윈도우를 닫는다.
		if (indexes != NULL)
		{
			free(indexes);
		}

		RemoveProp(hWnd, "count");
		RemoveProp(hWnd, "index");

		EndDialog(hWnd, 0);
	}

	return TRUE;
}

BOOL FindingForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCard* (*indexes);

	//7.1 윈도우를 닫는다.
	indexes = (BusinessCard * (*))GetWindowLongPtr(hWnd, GWLP_USERDATA);

	if (indexes != NULL)
	{
		free(indexes);
	}

	RemoveProp(hWnd, "count");
	RemoveProp(hWnd, "index");

	EndDialog(hWnd, 0);

	return TRUE;
}