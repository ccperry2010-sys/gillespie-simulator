// progress.cpp : implementation file
//

#include "stdafx.h"

#include "progress.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Cprogress dialog


Cprogress::Cprogress(CWnd* pParent /*=NULL*/)
	: CDialog(Cprogress::IDD, pParent)
{
	//{{AFX_DATA_INIT(Cprogress)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

/*
	BOOL Cprogress::Create()
	{

		return CDialog::Create(Cprogress::IDD_DIALOGBAR);
        

	}
*/

void Cprogress::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Cprogress)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Cprogress, CDialog)
	//{{AFX_MSG_MAP(Cprogress)
	  ON_BN_CLICKED(IDCANCEL, OnCancel)	
	// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Cprogress message handlers


void Cprogress::OnCancel() 
{
	// TODO: Add extra cleanup here
//	ptr.set_flag(false);
	CDialog::OnCancel();
}
