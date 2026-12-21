// Page_2.cpp : implementation file
//

#include "stdafx.h"
#include "sdi.h"
#include "Page_2.h"
//#include "..\page_2.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Page_2 property page

IMPLEMENT_DYNCREATE(Page_2, CPropertyPage)

Page_2::Page_2() : CPropertyPage(Page_2::IDD)
, sigmaSeed(0)
{
	//{{AFX_DATA_INIT(Page_2)
	m_Gillespie = -1;
	m_cycle = 0;
	m_seed = 0;
	//}}AFX_DATA_INIT
}

Page_2::~Page_2()
{
}

void Page_2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Page_2)
	DDX_Radio(pDX, IDC_GILLESPIE, m_Gillespie);
	DDX_Text(pDX, IDC_CYCLE, m_cycle);
	DDV_MinMaxInt(pDX, m_cycle, 1, 100000);
	DDX_Text(pDX, IDC_SEED, m_seed);
	DDV_MinMaxInt(pDX, m_seed, 0, 2147483647);
	//DDX_Text(pDX, IDC_sigma, sigmaSeed);
	//}}AFX_DATA_MAP
	
}


BEGIN_MESSAGE_MAP(Page_2, CPropertyPage)
	//{{AFX_MSG_MAP(Page_2)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
	ON_EN_CHANGE(IDC_SEED, OnEnChangeSeed)
	ON_BN_CLICKED(IDC_GILLESPIE, OnBnClickedGillespie)
//	ON_EN_CHANGE(IDC_sigma, OnEnChangesigma)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Page_2 message handlers

BOOL Page_2::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class
	SetModified(TRUE);
	return CPropertyPage::OnCommand(wParam, lParam);
}

void Page_2::OnEnChangeSeed()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}

void Page_2::OnBnClickedGillespie()
{
	// TODO: Add your control notification handler code here
}

void Page_2::OnEnChangesigma()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}
