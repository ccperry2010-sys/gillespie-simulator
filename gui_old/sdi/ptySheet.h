#if !defined(AFX_PTYSHEET_H__118C47D5_03EC_4317_84B6_C04C8D17BA7D__INCLUDED_)
#define AFX_PTYSHEET_H__118C47D5_03EC_4317_84B6_C04C8D17BA7D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ptySheet.h : header file
//
#include "Page_1b.h"
#include "Page_2.h"
/////////////////////////////////////////////////////////////////////////////
// CptySheet

class CptySheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CptySheet)

// Construction
public:
	CptySheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CptySheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attributes
public:
Page_1 m_pg1;
Page_2 m_pg2;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CptySheet)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CptySheet();

	// Generated message map functions
protected:
	//{{AFX_MSG(CptySheet)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PTYSHEET_H__118C47D5_03EC_4317_84B6_C04C8D17BA7D__INCLUDED_)
