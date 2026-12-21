#if !defined(AFX_PRGDIALOG_H__5FDE6186_07E1_4065_B3DC_BD1927B0108F__INCLUDED_)
#define AFX_PRGDIALOG_H__5FDE6186_07E1_4065_B3DC_BD1927B0108F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// prgDialog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CprgDialog dialog

class CprgDialog : public CDialog
{
// Construction
public:
	CprgDialog(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CprgDialog)
	enum { IDD = IDD_DIALOGBAR };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CprgDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CprgDialog)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PRGDIALOG_H__5FDE6186_07E1_4065_B3DC_BD1927B0108F__INCLUDED_)
