#if !defined(AFX_PAGE_1B_H__0C95BF54_BCB6_4A3E_A7C9_E79FCAAA470B__INCLUDED_)
#define AFX_PAGE_1B_H__0C95BF54_BCB6_4A3E_A7C9_E79FCAAA470B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Page_1b.h : header file
//

/////////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////////
// Page_a dialog

class Page_1 : public CPropertyPage
{
	DECLARE_DYNCREATE(Page_1)

// Construction
public:
	Page_1();
	~Page_1();
CString p_Filename1;
CString p_Filename2;
// Dialog Data
	//{{AFX_DATA(Page_1)
	enum { IDD = IDD_Page_1 };
		// NOTE - ClassWizard will add data members here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(Page_1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Page_1)
	afx_msg void OnInputfile();
	afx_msg void OnSavefile();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PAGE_1B_H__0C95BF54_BCB6_4A3E_A7C9_E79FCAAA470B__INCLUDED_)
