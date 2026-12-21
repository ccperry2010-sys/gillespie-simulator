// Page_1b.cpp : implementation file
//

#include "stdafx.h"
#include "sdi.h"
#include "Page_1b.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

////////////////////////////////////////////////////////////
// Page_a property page

IMPLEMENT_DYNCREATE(Page_1, CPropertyPage)

Page_1::Page_1() : CPropertyPage(Page_1::IDD)
{
	//{{AFX_DATA_INIT(Page_1)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

Page_1::~Page_1()
{
}

void Page_1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Page_1)
	DDX_Text(pDX, IDC_FILEOPEN, p_Filename1);
	DDX_Text(pDX, IDC_FILESAVE, p_Filename2);
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Page_1, CPropertyPage)
	//{{AFX_MSG_MAP(Page_1)
	ON_BN_CLICKED(IDC_INPUTFILE, OnInputfile)
	ON_BN_CLICKED(IDC_SAVEFILE, OnSavefile)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Page_a message handlers

void Page_1::OnInputfile() 
{
	// TODO: Add your control notification handler code here
	static char BASED_CODE szFilter[] = 
 		"All Files (*.*)|*.*|Text (*.txt)"\
		"|*.txt|Monte Carlo (.mc)|*.mc)||";
CFileDialog dlg(TRUE,NULL,p_Filename1,NULL,szFilter);
//	CFileDialog dlg(TRUE);
	if(dlg.DoModal()==IDOK)
	{
		p_Filename1=dlg.GetPathName();
		//FileOpen =TRUE;
		UpdateData(FALSE);

	}
}

void Page_1::OnSavefile() 
{
	// TODO: Add your control notification handler code here
	static char BASED_CODE szFilter[] = 
 		"All Files (*.*)|*.*|Text (*.txt)"\
		"|*.txt|Monte Carlo (.mc)|*.mc)||";
CFileDialog dlg(FALSE,NULL,p_Filename2,NULL,szFilter);
//	CFileDialog dlg(FALSE);
	if(dlg.DoModal()==IDOK)
	{
		p_Filename2=dlg.GetPathName();
		//FileSave =TRUE;
		UpdateData(FALSE);

	}
}
