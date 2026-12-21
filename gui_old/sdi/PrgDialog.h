#if !defined(AFX_PRGDIALOG_H__4EC7D1C5_79EA_4CDA_8BEC_FCFE76203ACA__INCLUDED_)
#define AFX_PRGDIALOG_H__4EC7D1C5_79EA_4CDA_8BEC_FCFE76203ACA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PrgDialog.h : header file
//
#define WM_GOODBYE WM_USER + 5
/////////////////////////////////////////////////////////////////////////////
// CPrgDialog dialog

class CPrgDialog : public CDialog
{
// Construction
public:
	CPrgDialog(CWnd* pParent = NULL);   // standard constructor
//	int m_nCount;
// Dialog Data
	//{{AFX_DATA(CPrgDialog)
	enum { IDD = IDD_DIALOG1 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA
	CPrgDialog(CView* pView); 
	BOOL Create();
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPrgDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
private:
	CView* m_pView;
protected:

	// Generated message map functions
	//{{AFX_MSG(CPrgDialog)
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnNMCustomdrawProgress2(NMHDR *pNMHDR, LRESULT *pResult);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PRGDIALOG_H__4EC7D1C5_79EA_4CDA_8BEC_FCFE76203ACA__INCLUDED_)
