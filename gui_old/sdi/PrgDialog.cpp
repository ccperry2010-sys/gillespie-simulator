// PrgDialog.cpp : implementation file
//

#include "stdafx.h"
#include "sdi.h"
#include "PrgDialog.h"
#include ".\prgdialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPrgDialog dialog


CPrgDialog::CPrgDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CPrgDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPrgDialog)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_pView = NULL;
}


void CPrgDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPrgDialog)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPrgDialog, CDialog)
	//{{AFX_MSG_MAP(CPrgDialog)
	//}}AFX_MSG_MAP
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_PROGRESS2, OnNMCustomdrawProgress2)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPrgDialog message handlers

void CPrgDialog::OnCancel() 
{
	// TODO: Add extra cleanup here
	if(m_pView!=NULL)
	{
		m_pView->PostMessage(WM_GOODBYE, IDCANCEL);
	} else
	{
	  CDialog::OnCancel();
	}

}

CPrgDialog::CPrgDialog(CView* pView)
{

m_pView = pView;


}
	
BOOL CPrgDialog::Create()
{

	return CDialog::Create(CPrgDialog::IDD);

}

void CPrgDialog::OnNMCustomdrawProgress2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: Add your control notification handler code here
	*pResult = 0;
}
