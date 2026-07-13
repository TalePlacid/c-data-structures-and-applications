#include "TakingOutForm.h"
#include "BusinessCardBook.h"
#include "resource.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <WinUser.h>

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


	//1.1 명함철 윈도우를 찾는다.
	businessCardBookWindow = FindWindow("#32770", "명함철");

	//1.2 명함철 윈도우의 명함철에서 꺼낸다.
	businessCardBook = (BusinessCardBook*)GetWindowLongPtr(businessCardBookWindow, GWLP_USERDATA);
	businessCard = TakeOut(businessCardBook, businessCardBook->current);

	//1.3 명함 정적 컨트롤에 쓴다.
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCard.personal.name);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCard.personal.position);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCard.personal.cellphoneNumber);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCard.personal.emailAddress);

	SendMessage(GetDlgItem(hWnd, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCard.company.name);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCard.company.address);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCard.company.telephoneNumber);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCard.company.faxNumber);
	SendMessage(GetDlgItem(hWnd, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCard.company.url);

	//1.4 남은 명함이 있으면, 명함철 윈도우의 명함 정적 컨트롤에서 쓴다.
	if (businessCardBook->current != NULL)
	{
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->personal.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->personal.position);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->personal.cellphoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->personal.emailAddress);

		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->company.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->company.address);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->company.telephoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->company.faxNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)businessCardBook->current->company.url);
	}
	else //1.5 남은 명함이 없으면, 명함철 윈도우의 명함 정적 컨트롤에서 공란으로 쓴다.
	{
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
	BusinessCardBook* businessCardBook;
	BusinessCard businessCard;
	HWND businessCardBookWindow;
	BusinessCard* index;

	//2.1 메시지 박스를 출력한다.
	selection = MessageBox(hWnd, "끼우시겠습니까?", "알림", MB_YESNOCANCEL);

	if (selection == IDYES) //2.2 예 버튼이 클릭되었다면,
	{
		//2.2.1 명함 정적 컨트롤에서 명함을 읽는다.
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


		//2.2.4 명함철 윈도우의 명함철에서 끼운다.
		businessCardBook = (BusinessCardBook*)GetWindowLongPtr(businessCardBookWindow, GWLP_USERDATA);
		index = TakeIn(businessCardBook, businessCard);

		//2.2.5 명함철 윈도우의 명함 정적 컨트롤에서 쓴다.
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_PERSONALNAME), WM_SETTEXT, 0, (LPARAM)index->personal.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_POSITION), WM_SETTEXT, 0, (LPARAM)index->personal.position);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_CELLPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->personal.cellphoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_EMAILADDRESS), WM_SETTEXT, 0, (LPARAM)index->personal.emailAddress);

		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_COMPANYNAME), WM_SETTEXT, 0, (LPARAM)index->company.name);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_ADDRESS), WM_SETTEXT, 0, (LPARAM)index->company.address);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_TELEPHONENUMBER), WM_SETTEXT, 0, (LPARAM)index->company.telephoneNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_FAXNUMBER), WM_SETTEXT, 0, (LPARAM)index->company.faxNumber);
		SendMessage(GetDlgItem(businessCardBookWindow, IDC_EDIT_URL), WM_SETTEXT, 0, (LPARAM)index->company.url);

		//2.2.6 윈도우를 닫는다.
		EndDialog(hWnd, 0);
	}
	else if (selection == IDNO) //2.3 아니오 버튼이 클릭되었으면,
	{
		//2.3.1 윈도우를 닫는다.
		EndDialog(hWnd, 0);
	}

	return TRUE;
}