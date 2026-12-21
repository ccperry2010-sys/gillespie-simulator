// DialogParse.cpp : implementation file
//

#include "stdafx.h"
#include "sdi.h"
#include "DialogParse.h"
#include ".\dialogparse.h"
//#include ".\dialogparse.h"
//#include ".\dialogparse.h"


// CDialogParse dialog

IMPLEMENT_DYNCREATE(CDialogParse, CDialog)

CDialogParse::CDialogParse(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogParse::IDD, pParent)
	
{
}

CDialogParse::~CDialogParse()
{
}

void CDialogParse::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BOOL CDialogParse::OnInitDialog()
{
	FileOpen = FALSE;
	FileSave = FALSE;
	//GetDlgItem(IDC_AV)->EnableWindow(FALSE);
	
	//return CDialog::OnInitDialog();
	CDialog::OnInitDialog();
	return TRUE;  // return TRUE  unless you set the focus to a control
}

BEGIN_MESSAGE_MAP(CDialogParse, CDialog)
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, OnBnClickedButton2)

ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()





// CDialogParse message handlers


void CDialogParse::OnBnClickedButton1()
{
	// TODO: Add your control notification handler code here
CFileDialog dlg(TRUE);
	
		if(dlg.DoModal()==IDOK)
	{
		cFile1=dlg.GetPathName();
		//FileOpen =TRUE;
		UpdateData(FALSE);

	}

}

void CDialogParse::OnBnClickedButton2()
{
	// TODO: Add your control notification handler code here
	CFileDialog dlg(FALSE);
	
	if(dlg.DoModal()==IDOK)
	{
		cFile2=dlg.GetPathName();
		//FileSave =TRUE;
		UpdateData(FALSE);
	}
}


	
	void CDialogParse::OnBnClickedOk()
	{
		// TODO: Add your control notification handler code here
		CDialog::OnOK();
	}

	
