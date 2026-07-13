#include "BusinessCardBookForm.h"
#include "TakingInForm.h"
#include "TakingOutForm.h"
#include "FindingForm.h"
#include "BusinessCardBook.h"
#include "resource.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <WinUser.h>

#pragma warning(disable:4996)

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	int response;

	response = DialogBox(hInstance, MAKEINTRESOURCE(IDD_BUSINESSCARDBOOKFORM), NULL, BusinessCardBookFormProc);

	return response;
}

BOOL CALLBACK BusinessCardBookFormProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	BOOL ret;

	switch (message)
	{
	case WM_INITDIALOG :
		ret = BusinessCardBookForm_OnInitDialog(hWnd, wParam, lParam);
		break;
	case WM_COMMAND:
		ret = BusinessCardBookForm_OnCommand(hWnd, wParam, lParam);
		break;
	case WM_CLOSE :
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
	case IDC_BUTTON_TAKEIN:
		ret = BusinessCardBookForm_OnTakeInButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_TAKEOUT:
		ret = BusinessCardBookForm_OnTakeOutButtonClicked(hWnd, wParam, lParam);
		break;
	case IDC_BUTTON_FIND:
		ret = BusinessCardBookForm_OnFindButtonClicked(hWnd, wParam, lParam);
		break;
#if 0
	case IDC_BUTTON_ARRANGE:
		ret = BusinessCardBookForm_OnArrangeButtonClicked(hWnd, wParam, lParam);
		break;
#endif
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL BusinessCardBookForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	BusinessCard* index;
	Long count;

	//1.1 명함철을 만든다.
	businessCardBook = (BusinessCardBook*)malloc(sizeof(BusinessCardBook));
	BusinessCardBook_Create(businessCardBook);
	SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)businessCardBook);

	//1.2 명함철에서 적재한다.
	count = Load(businessCardBook);

	//1.3 명함이 있으면,
	if (count > 0)
	{
		index = BusinessCardBook_First(businessCardBook); //1.3.1 명함철에서 첫번째 위치로 이동한다.

		//1.3.2 명함 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)index->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)index->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)index->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)index->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)index->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)index->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)index->company.url);
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	
	//10.1 명함철에서 저장한다.
	businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
	if (businessCardBook != NULL)
	{
		Save(businessCardBook);

		//10.2 명함철을 지운다.
		free(businessCardBook);
	}

	//10.3 윈도우를 닫는다.
	EndDialog(hWnd, 0);

	return TRUE;
}

BOOL BusinessCardBookForm_OnTakeInButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	if (HIWORD(wParam) == BN_CLICKED)
	{
		//6.1 끼우기 윈도우를 출력한다.
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_TAKINGINFORM), NULL, TakingInFormProc);
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnFirstButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	BusinessCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //2. 처음 버튼을 클릭했을 때,
	{
		//2.1 명함철에서 첫번째 위치로 이동한다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = BusinessCardBook_First(businessCardBook);

		//2.2 명함 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)index->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)index->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)index->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)index->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)index->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)index->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)index->company.url);
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnPreviousButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	BusinessCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //3. 이전 버튼을 클릭했을 때,
	{
		//3.1 명함철에서 이전 위치로 이동한다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = BusinessCardBook_Previous(businessCardBook);

		//3.2 명함 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)index->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)index->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)index->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)index->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)index->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)index->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)index->company.url);
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnNextButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	BusinessCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //4. 다음 버튼을 클릭했을 때,
	{
		//4.1 명함철에서 다음 위치로 이동한다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = BusinessCardBook_Next(businessCardBook);

		//4.2 명함 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)index->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)index->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)index->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)index->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)index->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)index->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)index->company.url);
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnLastButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	BusinessCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //5. 마지막 버튼을 클릭했을 때,
	{
		//5.1 명함철에서 마지막 위치로 이동한다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		index = BusinessCardBook_Last(businessCardBook);

		//5.2 명함 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)index->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)index->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)index->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)index->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)index->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)index->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)index->company.url);
	}

	return TRUE;
}
#if 0
BOOL BusinessCardBookForm_OnArrangeButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	BusinessCardBook* businessCardBook;
	BusinessCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //9. 정리하기 버튼을 클릭했을 때,
	{
		//9.1 명함철에서 정리한다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
		Arrange(businessCardBook);

		//9.2 명함철에서 첫번째 위치로 이동한다.
		index = First(businessCardBook);

		//9.3 명함 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)index->personal.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)index->personal.position);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->personal.cellphoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)index->personal.emailAddress);

		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)index->company.name);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)index->company.address);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->company.telephoneNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)index->company.faxNumber);
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)index->company.url);
	}

	return TRUE;
}
#endif
BOOL BusinessCardBookForm_OnTakeOutButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {

	if (HIWORD(wParam) == BN_CLICKED) //7. 꺼내기 버튼을 클릭했을 때,
	{
		//7.1 꺼내기 윈도우를 출력한다.
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_TAKINGOUTFORM), NULL, TakingOutFormProc);
	}

	return TRUE;
}

BOOL BusinessCardBookForm_OnFindButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {

	if (HIWORD(wParam) == BN_CLICKED) //8. 찾기 버튼을 클릭했을 때,
	{
		//8.1 찾기 윈도우를 출력한다.
		DialogBox((HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_FINDINGFORM), NULL, FindingFormProc);
	}

	return TRUE;
}