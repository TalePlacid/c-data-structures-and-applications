#include "TakingOutForm.h"
#include "BusinessCardBook.h"
#include "IndexCardSet.h"
#include "IndexCard.h"
#include "resource.h"

#include <WinUser.h>
#include <string.h>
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
	HWND businessCardBookWindow;
	BusinessCardBook* businessCardBook;
	BusinessCard businessCard;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR companyName[32];
	TCHAR personalName[16];
	IndexCard* indexCardLink;
	Long index;
	IndexCardSet* indexCardSet;
	HTREEITEM child;
	Long i = 0;
	BusinessCard* businessCardLink;
	HTREEITEM node;

	//1.1 명함철 윈도우를 찾는다.
	businessCardBookWindow = FindWindow("#32770", "명함철");

	//1.2 명함철 윈도우의 명함철에서 꺼낸다.
	businessCardBook = (BusinessCardBook*)GetWindowLongPtr(businessCardBookWindow, GWLP_USERDATA);
	businessCardLink = businessCardBook->current;
	businessCard = TakeOut(businessCardBook, businessCardLink);

	//1.3 명함을 쓴다.
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCard.personal.name);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCard.personal.position);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCard.personal.cellphoneNumber);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCard.personal.emailAddress);

	SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCard.company.name);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCard.company.address);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCard.company.telephoneNumber);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCard.company.faxNumber);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCard.company.url);

	//1.4 명함철 윈도우의 색인카드철에서 꺼낸다.
	indexCardSet = (IndexCardSet*)GetProp(businessCardBookWindow, "indexCardSet");
	IndexCardSet_TakeOut(indexCardSet, businessCard.company.name, businessCardLink);

	//1.5 명함철 윈도우의 트리뷰 컨트롤에서 성명노드를 삭제한다.
	root = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);

	parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

	item.mask = TVIF_TEXT;
	item.hItem = parent;
	item.pszText = companyName;
	item.cchTextMax = 32;
	SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

	while (parent != NULL && strcmp(companyName, businessCard.company.name) != 0)
	{
		parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
		item.hItem = parent;
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
	}

	child = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);
	item.hItem = child;
	item.pszText = personalName;
	item.cchTextMax = 16;
	SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
	while (child != NULL && strcmp(personalName, businessCard.personal.name))
	{
		child = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
		item.hItem = child;
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
	}

	SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_DELETEITEM, 0, (LPARAM)child);
	
	//1.6 부모노드의 자식노드가 없다면,
	node = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);
	if (node == NULL)
	{
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_DELETEITEM, 0, (LPARAM)parent);
	}

	//1.7 남아있는 명함이 있다면,
	if (businessCardBook->current != NULL)
	{
		//1.7.1 명함철 윈도우의 명함을 쓴다.
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->personal.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->personal.position);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->personal.cellphoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->personal.emailAddress);

		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->company.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->company.address);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->company.telephoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->company.faxNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->company.url);

		//1.7.2 명함철 윈도우의 트리뷰 컨트롤에서 선택한다.
		parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.hItem = parent;
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

		while (parent != NULL && strcmp(companyName, businessCardBook->current->company.name) != 0)
		{
			parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		}

		indexCardLink = IndexCardSet_Find(indexCardSet, businessCardBook->current->company.name);
		index = IndexCard_Find(indexCardLink, businessCardBook->current);

		child = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		i = 0;
		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		SetFocus(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
	}
	else //1.8 남아있는 명함이 없으면,
	{
		//1.8.1 명함철 윈도우의 명함을 공란으로 쓴다.
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)"");

		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)"");
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)"");
	}

	return TRUE;
}

BOOL TakingOutForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	int selection;
	TCHAR personalName[16];
	TCHAR position[16];
	TCHAR cellphoneNumber[16];
	TCHAR emailAddress[64];
	TCHAR companyName[32];
	TCHAR address[256];
	TCHAR telephoneNumber[16];
	TCHAR faxNumber[16];
	TCHAR url[64];
	BusinessCard businessCard;
	HWND businessCardBookWindow;
	BusinessCardBook* businessCardBook;
	BusinessCard* businessCardLink;
	IndexCardSet* indexCardSet;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR parentName[32];
	TVINSERTSTRUCT insertStruct = { 0, };
	HTREEITEM child;

	//2.1 메시지 박스로 알림을 출력한다.
	selection = MessageBox(hWnd, "끼우시겠습니까?", "알림", MB_YESNOCANCEL);

	//2.2 예를 선택했다면,
	if (selection == IDYES)
	{
		//2.2.1 명함을 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_GETTEXT, (WPARAM)16, (LPARAM)personalName);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_GETTEXT, (WPARAM)16, (LPARAM)position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_GETTEXT, (WPARAM)16, (LPARAM)cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_GETTEXT, (WPARAM)64, (LPARAM)emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_GETTEXT, (WPARAM)32, (LPARAM)companyName);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_GETTEXT, (WPARAM)256, (LPARAM)address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_GETTEXT, (WPARAM)16, (LPARAM)telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_GETTEXT, (WPARAM)16, (LPARAM)faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_GETTEXT, (WPARAM)64, (LPARAM)url);

		//2.2.2 명함을 만든다.
		strcpy(businessCard.personal.name, personalName);
		strcpy(businessCard.personal.position, position);
		strcpy(businessCard.personal.cellphoneNumber, cellphoneNumber);
		strcpy(businessCard.personal.emailAddress, emailAddress);

		strcpy(businessCard.company.name, companyName);
		strcpy(businessCard.company.address, address);
		strcpy(businessCard.company.telephoneNumber, telephoneNumber);
		strcpy(businessCard.company.faxNumber, faxNumber);
		strcpy(businessCard.company.url, url);

		//2.2.3 명함철 윈도우를 찾는다.
		businessCardBookWindow = FindWindow("#32770", "명함철");

		//2.2.4 명함철 윈도우의 명함철에서 끼운다
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(businessCardBookWindow, GWLP_USERDATA);
		businessCardLink = TakeIn(businessCardBook, businessCard);

		//2.2.5 명함철 윈도우의 명함을 쓴다.
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.position);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.cellphoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.emailAddress);

		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.address);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.telephoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.faxNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.url);

		//2.2.6 명함철 윈도우의 색인카드집에서 끼운다.
		indexCardSet = (IndexCardSet*)GetProp(businessCardBookWindow, "indexCardSet");
		IndexCardSet_TakeIn(indexCardSet, businessCardLink);
		IndexCardSet_Arrange(indexCardSet);

		//2.2.7 명함철 윈도의 트리뷰 컨트롤에서 상호노드를 찾는다.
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

		//2.2.8 찾지 못했으면,
		if (parent == NULL)
		{
			//2.2.8.1 명함철 윈도우의 트리뷰 컨트롤에서 상호노드를 추가한다.
			insertStruct.hParent = root;
			insertStruct.hInsertAfter = TVI_SORT;
			insertStruct.item.mask = TVIF_TEXT;
			insertStruct.item.pszText = businessCardLink->company.name;
			parent = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);
		}

		//2.2.9 명함철 윈도우의 트리뷰 컨트롤에서 상호노드의 자식노드를 추가한다.
		insertStruct.hParent = parent;
		insertStruct.hInsertAfter = TVI_SORT;
		insertStruct.item.mask = TVIF_TEXT;
		insertStruct.item.pszText = businessCardLink->personal.name;
		child = SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

		//2.2.10 명함철 윈도우의 트리뷰 컨트롤에서 선택한다.
		SetFocus(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);

		//2.2.11 윈도우를 닫는다.
		EndDialog(hWnd, 0);
	}
	else if (selection == IDNO) //2.3 아니오를 선택했다면,
	{
		EndDialog(hWnd, 0); //2.3.1 윈도우를 닫는다.
	}
}