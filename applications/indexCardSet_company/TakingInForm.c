#include "TakingInForm.h"
#include "BusinessCardBook.h"
#include "IndexCardSet.h"
#include "IndexCard.h"
#include "resource.h"

#include <WinUser.h>
#include <string.h>
#include <CommCtrl.h>
#include <stdio.h>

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
	case IDC_EDIT_COMPANYNAME:
		ret = TakingInForm_OnCompanyNameEditFocusKilled(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL TakingInForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR positions[][16] = { "사원", "주임", "대리" , "과장" , "차장" , "부장" , "이사" , "상사" , "전무" , "부사장" , "사장" , "직접입력" };
	TCHAR domainAddresses[][32] = { "naver.com", "gmail.com", "hanmail.net", "직접입력"};
	Long i;

	//1.1 직책 콤보박스 컨트롤에서 항목들을 추가한다.
	for (i = 0; i < sizeof(positions)/sizeof(positions[0]); i++)
	{
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_POSITION), CB_ADDSTRING, 0, (LPARAM)positions[i]);
	}

	//1.2 도메인주소 콤보박스 컨트롤에서 항목들을 추가한다.
	for (i = 0; i < sizeof(domainAddresses) / sizeof(domainAddresses[0]); i++)
	{
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_DOMAINADDRESS), CB_ADDSTRING, 0, (LPARAM)domainAddresses[i]);
	}

	return TRUE;
}

BOOL TakingInForm_OnCompanyNameEditFocusKilled(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR companyName[32];
	BusinessCard* businessCardLink;
	HWND businessCardBookWindow;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR parentName[32];
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;

	if (HIWORD(wParam) == EN_KILLFOCUS) //1. 상호 에디트 컨트롤이 포커스를 잃었을 때,
	{
		//1.1 상호 에디트 컨트롤에서 상호를 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_GETTEXT, (WPARAM)32, (LPARAM)companyName);

		//1.2 명함철 윈도우를 찾는다.
		businessCardBookWindow = FindWindow("#32770", "명함철");

		//1.3 명함철 윈도우의 트리뷰 컨트롤에서 상호노드를 찾는다.
		root = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);
		parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);
		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = parentName;
		item.cchTextMax = 32;
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

		while (parent != NULL && strcmp(parentName, companyName) != 0)
		{
			parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		}

		//1.4 찾았으면,
		if (parent != NULL)
		{
			indexCardSet = (IndexCardSet*)GetProp(businessCardBookWindow, "indexCardSet");
			indexCardLink = IndexCardSet_Find(indexCardSet, parentName);
			businessCardLink = IndexCard_GetAt(indexCardLink, 0);

			//1.4.1 주소, 전화번호, 팩스번호, URL을 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.address);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.telephoneNumber);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.faxNumber);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.url);

		}
	}
}

BOOL TakingInForm_OnTakeInButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR personalName[16];
	TCHAR position[16];
	TCHAR cellphoneNumber[16];
	TCHAR emailAddress[64];
	TCHAR domainAddress[32];
	TCHAR companyName[32];
	TCHAR address[256];
	TCHAR telephoneNumber[16];
	TCHAR faxNumber[16];
	TCHAR url[64];
	BusinessCard businessCard;
	HWND businessCardBookWindow;
	BusinessCard* businessCardLink;
	BusinessCardBook* businessCardBook;
	IndexCardSet* indexCardSet;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	HTREEITEM child;
	TCHAR parentName[32];
	TVINSERTSTRUCT insertStruct = { 0, };

	if (HIWORD(wParam) == BN_CLICKED) //2. 끼우기 버튼을 클릭했을 때,
	{
		//2.1 명함을 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_GETTEXT, (WPARAM)16, (LPARAM)personalName);
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_POSITION), WM_GETTEXT, (WPARAM)16, (LPARAM)position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_GETTEXT, (WPARAM)16, (LPARAM)cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_GETTEXT, (WPARAM)64, (LPARAM)emailAddress);
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_DOMAINADDRESS), WM_GETTEXT, (WPARAM)32, (LPARAM)domainAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_GETTEXT, (WPARAM)32, (LPARAM)companyName);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_GETTEXT, (WPARAM)256, (LPARAM)address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_GETTEXT, (WPARAM)16, (LPARAM)telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_GETTEXT, (WPARAM)16, (LPARAM)faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_GETTEXT, (WPARAM)64, (LPARAM)url);

		//2.2 명함을 만든다.
		strcpy(businessCard.personal.name, personalName);
		strcpy(businessCard.personal.position, position);
		strcpy(businessCard.personal.cellphoneNumber, cellphoneNumber);
		sprintf(emailAddress, "%s@%s", emailAddress, domainAddress);
		strcpy(businessCard.personal.emailAddress, emailAddress);

		strcpy(businessCard.company.name, companyName);
		strcpy(businessCard.company.address, address);
		strcpy(businessCard.company.telephoneNumber, telephoneNumber);
		strcpy(businessCard.company.faxNumber, faxNumber);
		strcpy(businessCard.company.url, url);

		//2.3 명함철 윈도우를 찾는다.
		businessCardBookWindow = FindWindow("#32770", "명함철");

		//2.4 명함철 윈도우의 명함철에서 끼운다
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(businessCardBookWindow, GWLP_USERDATA);
		businessCardLink = TakeIn(businessCardBook, businessCard);

		//2.5 명함철 윈도우의 명함을 쓴다.
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.position);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.cellphoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.emailAddress);

		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.address);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.telephoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.faxNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.url);

		//2.6 명함철 윈도우의 색인카드집에서 끼운다.
		indexCardSet = (IndexCardSet*)GetProp(businessCardBookWindow, "indexCardSet");
		IndexCardSet_TakeIn(indexCardSet, businessCardLink);
		IndexCardSet_Arrange(indexCardSet);

		//2.7 명함철 윈도의 트리뷰 컨트롤에서 상호노드를 찾는다.
		root = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);

		parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = parentName;
		item.cchTextMax = 32;
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

		while (parent != NULL && strcmp(parentName, businessCardLink->company.name) != 0)
		{
			parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		}

		//2.8 찾지 못했으면,
		if (parent == NULL)
		{
			//2.8.1 명함철 윈도우의 트리뷰 컨트롤에서 상호노드를 추가한다.
			insertStruct.hParent = root;
			insertStruct.hInsertAfter = TVI_SORT;
			insertStruct.item.mask = TVIF_TEXT;
			insertStruct.item.pszText = businessCardLink->company.name;
			parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);
		}

		//2.9 명함철 윈도우의 트리뷰 컨트롤에서 상호노드의 자식노드를 추가한다.
		insertStruct.hParent = parent;
		insertStruct.hInsertAfter = TVI_SORT;
		insertStruct.item.mask = TVIF_TEXT;
		insertStruct.item.pszText = businessCardLink->personal.name;
		child = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

		//2.10 명함철 윈도우의 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);

		//2.11 윈도우를 닫는다.
		EndDialog(hWnd, 0);
	}

	return TRUE;
}

BOOL TakingInForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	EndDialog(hWnd, 0);

	return TRUE;
}