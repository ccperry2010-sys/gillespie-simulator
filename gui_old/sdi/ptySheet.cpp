// ptySheet.cpp : implementation file
//

#include "stdafx.h"
#include "sdi.h"
#include "ptySheet.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CptySheet

IMPLEMENT_DYNAMIC(CptySheet, CPropertySheet)

CptySheet::CptySheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
	AddPage(&m_pg1);
	AddPage(&m_pg2);
}

CptySheet::CptySheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
	AddPage(&m_pg1);
	AddPage(&m_pg2);
}

CptySheet::~CptySheet()
{
}


BEGIN_MESSAGE_MAP(CptySheet, CPropertySheet)
	//{{AFX_MSG_MAP(CptySheet)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CptySheet message handlers
