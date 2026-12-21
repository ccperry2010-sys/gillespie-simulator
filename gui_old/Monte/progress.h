#if !defined(AFX_PROGRESS_H__B0814ADC_961D_423F_9427_5CCDDFA94292__INCLUDED_)
#define AFX_PROGRESS_H__B0814ADC_961D_423F_9427_5CCDDFA94292__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// progress.h : header file
//
#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// Cprogress dialog

class Cprogress : public CDialog
{
// Construction
public:
	Cprogress(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(Cprogress)
	enum { IDD = IDD_DIALOGBAR };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Cprogress)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Cprogress)
		// NOTE: the ClassWizard will add member functions here
	
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROGRESS_H__B0814ADC_961D_423F_9427_5CCDDFA94292__INCLUDED_)
