// sdiView.h : interface of the CSdiView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_SDIVIEW_H__A86C3621_EC50_40B8_BECA_F26A79086727__INCLUDED_)
#define AFX_SDIVIEW_H__A86C3621_EC50_40B8_BECA_F26A79086727__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "ptySheet.h"
#include "sdiDoc.h"
#include "PrgDialog.h"
class CSdiView;

class CSdiView : public CEditView
{
protected: // create from serialization only
	CSdiView();
	DECLARE_DYNCREATE(CSdiView)
	
// Attributes
public:
	CSdiDoc* GetDocument();
private:
	CPrgDialog* modelss;
//	CDialogParse* CDialogAv;
// Operations
public:
int m_nCount;
int nMaxCount;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSdiView)
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CSdiView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CSdiView)
	afx_msg void OnFileOpen();
	afx_msg void OnRun();
	afx_msg void OnUpdateRun(CCmdUI* pCmdUI);
	//}}AFX_MSG

	afx_msg LRESULT OnGoodbye(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
public:
	//afx_msg void OnSimulationAverage();
	afx_msg void OnMenu32779();
	afx_msg void OnUpdateMenu32779(CCmdUI *pCmdUI);
};

#ifndef _DEBUG  // debug version in sdiView.cpp
inline CSdiDoc* CSdiView::GetDocument()
   { return (CSdiDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SDIVIEW_H__A86C3621_EC50_40B8_BECA_F26A79086727__INCLUDED_)
