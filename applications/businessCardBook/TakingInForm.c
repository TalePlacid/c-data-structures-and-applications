#include "TakingInForm.h"
#include "BusinessCardBook.h"
#include "resource.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <WinUser.h>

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


BOOL TakingInForm_OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR positions[][16] = { "사원", "주임", "대리" , "과장" , "차장" , "부장" , "이사" , "상무", "전무", "부사장", "사장", "직접입력" };
	TCHAR domainAddresses[][32] = { "naver.com", "hanmail.net", "gmail.com", "직접입력" };
	Long i;

	//1.1 직책 콤보박스 컨트롤에서 직책 항목들을 추가한다.
	for (i = 0; i < sizeof(positions) / sizeof(positions[0]); i++)
	{
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_POSITION), CB_ADDSTRING, 0, (LPARAM)positions[i]);
	}

	//1.2 이메일주소 콤보박스 컨트롤에서 도메일주소 항목들을 추가한다.
	for (i = 0; i < sizeof(domainAddresses) / sizeof(domainAddresses[0]); i++)
	{
		SendMessage(GetDlgItem(hWnd, IDC_COMBO_DOMAINADDRESS), CB_ADDSTRING, 0, (LPARAM)domainAddresses[i]);
	}

	return TRUE;
}

BOOL TakingInForm_OnClose(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	//4.1 윈도우를 닫는다.
	EndDialog(hWnd, 0);

	return TRUE;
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

BOOL TakingInForm_OnTakeInButtonClicked(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR personalName[16];
	TCHAR position[16];
	TCHAR cellphoneNumber[16];
	TCHAR emailAddress[64];
	TCHAR companyName[32];
	TCHAR address[256];
	TCHAR telephoneNumber[16];
	TCHAR faxNumber[16];
	TCHAR url[64];
	TCHAR domainAddress[32];
	BusinessCard businessCard;
	HWND businessCardBookWindow;
	BusinessCardBook* businessCardBook;
	BusinessCard* index;

	if (HIWORD(wParam) == BN_CLICKED) //3. 끼우기 버튼이 클릭했을 때,
	{
		//3.1 명함 에디트 컨트롤에서 읽는다.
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

		//3.2 명함을 만든다.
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
		
		//3.3 명함철 윈도우를 찾는다.
		businessCardBookWindow = FindWindow("#32770", "명함철");

		//3.4 명함철 윈도우의 명함철에서 끼운다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(businessCardBookWindow, GWLP_USERDATA);
		index = TakeIn(businessCardBook, businessCard);

		//3.5 명함철 윈도우의 명함 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)index->personal.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)index->personal.position);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->personal.cellphoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)index->personal.emailAddress);

		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)index->company.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)index->company.address);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->company.telephoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)index->company.faxNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)index->company.url);
		
		//3.6 윈도우를 닫는다.
		EndDialog(hWnd, 0);
	}

	return TRUE;
}

BOOL TakingInForm_OnCompanyNameEditFocusKilled(HWND hWnd, WPARAM wParam, LPARAM lParam) {
	TCHAR companyName[32];
	HWND businessCardBookWindow;
	BusinessCardBook* businessCardBook;
	BusinessCard* index;

	if (HIWORD(wParam) == EN_KILLFOCUS)
	{
		//2.1 상호에디트 컨트롤에서 상호를 읽는다.
		SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_GETTEXT, (WPARAM)32, (LPARAM)companyName);

		//2.2 명함철 윈도를 찾는다.
		businessCardBookWindow = FindWindow("#32770", "명함철");

		//2.3 명함철 윈도우의 명함철에서 상호로 찾는다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(businessCardBookWindow, GWLP_USERDATA);
		index = FindByCompanyName(businessCardBook, companyName);

		//2.4 찾았으면, 회사 에디트 컨트롤에서 쓴다.
		if (index != NULL)
		{
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)index->company.address);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->company.telephoneNumber);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)index->company.faxNumber);
			SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)index->company.url);
		}
	}

	return TRUE;
}