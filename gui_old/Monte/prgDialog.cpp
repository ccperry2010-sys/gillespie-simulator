// prgDialog.cpp : implementation file
//

#include "stdafx.h"
#include "monte.h"
#include "prgDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CprgDialog dialog


CprgDialog::CprgDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CprgDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(CprgDialog)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CprgDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CprgDialog)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CprgDialog, CDialog)
	//{{AFX_MSG_MAP(CprgDialog)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CprgDialog message handlers
