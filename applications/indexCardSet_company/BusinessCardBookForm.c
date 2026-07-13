#include "BusinessCardBookForm.h"
#include "TakingInForm.h"
#include "TakingOutForm.h"
#include "FindingForm.h"
#include "BusinessCardBook.h"
#include "IndexCardSet.h"
#include "IndexCard.h"
#include "resource.h"

#include <stdlib.h>
#include <commctrl.h>
#include <WinUser.h>
#include <string.h>

#pragma warining(disable:4996)

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	BOOL response;

	response = DialogBox(hInstance, MAKEINTRESOURCE(IDD_BUSINESSCARDBOOKFORM), NULL, BusinessCardBookFormProc);

	return response;
}

BOOL CALLBACK BusinessCardBookFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
	case WM_INITDIALOG:
		ret = BusinessCardBookForm_OnInitDialog(hWnd, wParam, lParam);
		break;
	case WM_COMMAND:
		ret = BusinessCardBookForm_OnCommand(hWnd, wParam, lParam);
		break;
	case WM_NOTIFY:
		ret = BusinessCardBookForm_OnNotify(hWnd, wParam, lParam);
		break;	
	case WM_CLOSE:
		ret = BusinessCardBookForm_OnClose(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL BusinessCardBookForm_OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (LOWORD(wParam))
	{
	case IDC_BUTTON_TAKEIN:
		ret = BusinessCardBookForm_OnTakeInButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_TAKEOUT:
		ret = BusinessCardBookForm_OnTakeOutButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_FIND:
		ret = BusinessCardBookForm_OnFindButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_ARRANGE:
		ret = BusinessCardBookForm_OnArrangeButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_FIRST:
		ret = BusinessCardBookForm_OnFirstButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_PREVIOUS:
		ret = BusinessCardBookForm_OnPreviousButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_NEXT:
		ret = BusinessCardBookForm_OnNextButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_LAST:
		ret = BusinessCardBookForm_OnLastButtonClicked(hWnd, wParam, lParam);
		break;	
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL BusinessCardBookForm_OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (wParam)
	{
	case IDC_TREE_INDEXCARDSET:
		ret = BusinessCardBookForm_OnTreeViewPersonalNameNodeDoubleClicked(hWnd, wParam, lParam);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL BusinessCardBookForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	IndexCardSet* indexCardSet;
	TVINSERTSTRUCT insertStruct = { 0, };
	HTREEITEM root;
	Long count;
	BusinessCard* businessCardLink;
	BusinessCard* previous = NULL;
	IndexCard(*indexCards);
	Long i = 0;
	HTREEITEM parent;
	Long j;
	TVITEM item = { 0, };
	TCHAR companyName[32];
	TCHAR personalName[16];
	Long index;
	HTREEITEM child;
	IndexCard* indexCardLink;

	//1.1 명함철을 만든다.
	businessCardBook = (BusinessCardBook*)malloc(sizeof(BusinessCardBook));
	BusinessCardBook_Create(businessCardBook);
	SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)businessCardBook);

	//1.2 색인카드집을 만든다.
	indexCardSet = (IndexCardSet*)malloc(sizeof(IndexCardSet));
	IndexCardSet_Create(indexCardSet);
	SetProp(hWnd, "indexCardSet", (HANDLE)indexCardSet);

	//1.3 트리뷰 컨트롤에서 루트 노드를 추가한다.
	insertStruct.hParent = NULL;
	insertStruct.hInsertAfter = TVI_LAST;
	insertStruct.item.mask = TVIF_TEXT;
	insertStruct.item.pszText = "회사들";
	root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

	//1.4 명함철에서 적재한다.
	count = Load(businessCardBook);

	//1.5 명함이 있으면,
	if (count > 0)
	{
		//1.5.1 명함철에서 첫번째 위치로 이동한다.
		businessCardLink = BusinessCardBook_First(businessCardBook);

		//1.5.2 명함을 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.url);

		//1.5.3 처음부터 마지막까지 반복한다.
		while (businessCardLink != previous)
		{
			//1.5.3.1 색인카드집에서 끼운다.
			IndexCardSet_TakeIn(indexCardSet, businessCardLink);
			previous = businessCardLink;
			businessCardLink = BusinessCardBook_Next(businessCardBook);
		}

		//1.5.4 색인카드집에서 정리된다.
		IndexCardSet_Arrange(indexCardSet);

		//1.5.5 색인카드집에서 목록을 만든다.
		MakeList(indexCardSet, &indexCards, &count);

		//1.5.6 트리뷰 컨트롤에서 노드들을 추가한다.
		while (i < count)
		{
			insertStruct.hParent = root;
			insertStruct.item.pszText = indexCards[i].name;
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

			j = 0;
			while (j < indexCards[i].length)
			{
				businessCardLink = IndexCard_GetAt(indexCards + i, j);
				insertStruct.hParent = parent;
				insertStruct.item.pszText = businessCardLink->personal.name;
				SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);
				
				j++;
			}

			i++;
		}
		
		//1.5.7 트리뷰 컨트롤에서 첫번째 명함의 색인을 선택한다.
		businessCardLink = BusinessCardBook_First(businessCardBook);

		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);
		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = companyName;
		item.cchTextMax = 32;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

		while (parent != NULL && strcmp(companyName, businessCardLink->company.name) != 0)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		}

		indexCardLink = IndexCardSet_Find(indexCardSet, businessCardLink->company.name);
		index = IndexCard_Find(indexCardLink, businessCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		i = 0;
		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
		
			i++;
		}

		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);

		if (indexCards != NULL)
		{
			free(indexCards);
		}

	}

	return FALSE;
}

BOOL BusinessCardBookForm_OnTakeInButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {

	if (HIWORD(wParam) == BN_CLICKED) //2. 끼우기 버튼을 클릭했을 때,
	{
		//2.1 끼우기 윈도우를 출력한다.
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_TAKINGINFORM), NULL, TakingInFormProc);
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnTakeOutButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	
	if (HIWORD(wParam) == BN_CLICKED) //3. 꺼내기 버튼을 클릭했을 때,
	{
		//3.1 꺼내기 윈도우를 출력한다.
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_TAKINGOUTFORM), NULL, TakingOutFormProc);
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {

	if (HIWORD(wParam) == BN_CLICKED) //4. 찾기 버튼을 클릭했을 때,
	{
		//4.1 찾기 윈도우를 출력한다.
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_FINDINGFORM), NULL, FindingFormProc);
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnArrangeButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	IndexCardSet* indexCardSet;
	IndexCard(*indexCards);
	Long count;
	TVINSERTSTRUCT insertStruct = { 0, };
	HTREEITEM root;
	Long i = 0;
	HTREEITEM parent;
	Long j;
	BusinessCard* businessCardLink;
	BusinessCardBook* businessCardBook;
	TVITEM item = { 0, };
	TCHAR companyName[32];
	IndexCard* indexCardLink;
	Long index;
	HTREEITEM child;

	if (HIWORD(wParam) == BN_CLICKED) //5. 정리하기 버튼이 클릭되었을 때,
	{
		//5.1 색인카드집에서 정리한다.
		indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
		IndexCardSet_Arrange(indexCardSet);

		//5.2 색인카드집에서 목록을 만든다.
		MakeList(indexCardSet, &indexCards, &count);

		//5.3 트리뷰 컨트롤에서 모든 항목을 삭제한다.
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_DELETEITEM, 0, (LPARAM)TVI_ROOT);

		//5.4 트리뷰 컨트롤에서 노드들을 추가한다.
		insertStruct.hParent = NULL;
		insertStruct.hInsertAfter = TVI_LAST;
		insertStruct.item.mask = TVIF_TEXT;
		insertStruct.item.pszText = "회사들";
		root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

		while (i < count)
		{
			insertStruct.hParent = root;
			insertStruct.item.pszText = indexCards[i].name;
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

			j = 0;
			while (j < indexCards[i].length)
			{
				businessCardLink = IndexCard_GetAt(indexCards + i, j);
				insertStruct.hParent = parent;
				insertStruct.item.pszText = businessCardLink->personal.name;
				SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_INSERTITEM, 0, (LPARAM)&insertStruct);

				j++;
			}

			i++;
		}

		//5.5 명함철에서 첫번째 명함으로 이동한다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		businessCardLink = BusinessCardBook_First(businessCardBook);

		//5.6 명함을 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.url);
		
		//5.7 트리뷰 컨트롤에서 선택한다.
		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = companyName;
		item.cchTextMax = 32;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

		while (parent != NULL && strcmp(companyName, businessCardLink->company.name)!=0)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		}

		indexCardLink = IndexCardSet_Find(indexCardSet, businessCardLink->company.name);
		index = IndexCard_Find(indexCardLink, businessCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		i = 0;
		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);

		if (indexCards != NULL)
		{
			free(indexCards);
		}
	}

	return TRUE;
}
BOOL BusinessCardBookForm_OnFirstButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	BusinessCard* businessCardLink;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR companyName[32];
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;
	Long index;
	Long i = 0;
	HTREEITEM child;

	if (HIWORD(wParam) == BN_CLICKED) //6. 처음 버튼을 클릭했을때,
	{
		//6.1 명함철에서 첫번쨰 위치로 이동한다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		businessCardLink = BusinessCardBook_First(businessCardBook);

		//6.2 명함을 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.url);

		//6.3 트리뷰 컨트롤에서 선택한다.
		root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);
		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = companyName;
		item.cchTextMax = 32;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

		while (parent != NULL && strcmp(companyName, businessCardLink->company.name) != 0)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		}

		indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
		indexCardLink = IndexCardSet_Find(indexCardSet, businessCardLink->company.name);
		index = IndexCard_Find(indexCardLink, businessCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
	}

	return TRUE;

}

BOOL BusinessCardBookForm_OnPreviousButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	BusinessCard* businessCardLink;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR companyName[32];
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;
	Long index;
	Long i = 0;
	HTREEITEM child;

	if (HIWORD(wParam) == BN_CLICKED) //7. 이전 버튼을 클릭했을때,
	{
		//7.1 명함철에서 이전 위치로 이동한다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		businessCardLink = BusinessCardBook_Previous(businessCardBook);

		//7.2 명함을 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.url);

		//7.3 트리뷰 컨트롤에서 선택한다.
		root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);
		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = companyName;
		item.cchTextMax = 32;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

		while (parent != NULL && strcmp(companyName, businessCardLink->company.name) != 0)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		}

		indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
		indexCardLink = IndexCardSet_Find(indexCardSet, businessCardLink->company.name);
		index = IndexCard_Find(indexCardLink, businessCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
	}

	return TRUE;

}

BOOL BusinessCardBookForm_OnNextButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	BusinessCard* businessCardLink;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR companyName[32];
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;
	Long index;
	Long i = 0;
	HTREEITEM child;

	if (HIWORD(wParam) == BN_CLICKED) //8. 다음 버튼을 클릭했을때,
	{
		//8.1 명함철에서 다음 위치로 이동한다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		businessCardLink = BusinessCardBook_Next(businessCardBook);

		//8.2 명함을 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.url);

		//8.3 트리뷰 컨트롤에서 선택한다.
		root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);
		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = companyName;
		item.cchTextMax = 32;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

		while (parent != NULL && strcmp(companyName, businessCardLink->company.name) != 0)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		}

		indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
		indexCardLink = IndexCardSet_Find(indexCardSet, businessCardLink->company.name);
		index = IndexCard_Find(indexCardLink, businessCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnLastButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	BusinessCard* businessCardLink;
	HTREEITEM root;
	HTREEITEM parent;
	TVITEM item = { 0, };
	TCHAR companyName[32];
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;
	Long index;
	Long i = 0;
	HTREEITEM child;

	if (HIWORD(wParam) == BN_CLICKED) //9. 마지막 버튼을 클릭했을때,
	{
		//9.1 명함철에서 마지막 위치로 이동한다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		businessCardLink = BusinessCardBook_Last(businessCardBook);

		//9.2 명함을 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.url);

		//9.3 트리뷰 컨트롤에서 선택한다.
		root = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_ROOT, (LPARAM)NULL);
		parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)root);

		item.mask = TVIF_TEXT;
		item.hItem = parent;
		item.pszText = companyName;
		item.cchTextMax = 32;
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

		while (parent != NULL && strcmp(companyName, businessCardLink->company.name) != 0)
		{
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)parent);
			item.hItem = parent;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);
		}

		indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");
		indexCardLink = IndexCardSet_Find(indexCardSet, businessCardLink->company.name);
		index = IndexCard_Find(indexCardLink, businessCardLink);

		child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

		while (i < index && child != NULL)
		{
			child = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)child);
			i++;
		}

		SetFocus(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET));
		SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_SELECTITEM, (WPARAM)TVGN_CARET, (LPARAM)child);
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnTreeViewPersonalNameNodeDoubleClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	HTREEITEM selected;
	HTREEITEM parent;
	Long index = 0;
	HTREEITEM node;
	IndexCardSet* indexCardSet;
	IndexCard* indexCardLink;
	TCHAR companyName[32];
	BusinessCard* businessCardBook;
	TVITEM item = { 0, };
	BusinessCard* businessCardLink;

	if (((LPNMHDR)lParam)->code == NM_DBLCLK) //10. 트리뷰 컨트롤의 성명노드를 더블클릭했을 때,
	{
		//10.1 트리뷰 컨트롤에서 성명노드의 핸들을 읽는다.
		selected = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CARET, (LPARAM)NULL);
		
		node = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)selected);
		if (node == NULL)
		{
			//10.2 트리뷰 컨트롤에서 부모노드의 핸들을 읽는다.
			parent = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_PARENT, (LPARAM)selected);
			
			//10.3 트리뷰 컨트롤에서 성명노드가 몇번째 자식인지 센다.
			node = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_CHILD, (LPARAM)parent);

			while (node != NULL && node != selected)
			{
				index++;
				node = SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETNEXTITEM, (WPARAM)TVGN_NEXT, (LPARAM)node);
			}

			//10.4 색인카드집에서 찾는다.
			indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");

			item.mask = TVIF_TEXT;
			item.hItem = parent;
			item.pszText = companyName;
			item.cchTextMax = 32;
			SendMessage(GetDlgItem(hWnd, IDC_TREE_INDEXCARDSET), TVM_GETITEM, 0, (LPARAM)&item);

			indexCardLink = IndexCardSet_Find(indexCardSet, companyName);
			businessCardLink = IndexCard_GetAt(indexCardLink, index);

			//10.5 명함철에서 이동한다.
			businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
			businessCardLink = BusinessCardBook_Move(businessCardBook, businessCardLink);

			//10.6 명함을 쓴다.
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.name);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.position);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.cellphoneNumber);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->personal.emailAddress);

			SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.name);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.address);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.telephoneNumber);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.faxNumber);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardLink->company.url);
		}
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	IndexCardSet* indexCardSet;

	//11.1 명함철에서 저장한다.
	businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
	if (businessCardBook != NULL)
	{
		Save(businessCardBook);
		BusinessCardBook_Destroy(businessCardBook); //1.2 명함철을 지운다.
		free(businessCardBook);
	}

	//11.3 색인카드집을 지운다.
	indexCardSet = (IndexCardSet*)GetProp(hWnd, "indexCardSet");

	if (indexCardSet != NULL)
	{
		free(indexCardSet);
	}

	RemoveProp(hWnd, "indexCardSet");

	//11.4 윈도우를 닫는다.
	EndDialog(hWnd, 0);

	return TRUE;
}