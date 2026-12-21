// sdiDoc.h : interface of the CSdiDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_SDIDOC_H__F1215341_D16A_45A3_8EB7_D4185A96217B__INCLUDED_)
#define AFX_SDIDOC_H__F1215341_D16A_45A3_8EB7_D4185A96217B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "..\monte\trdata.h"
#include "..\Monte\Algol7.h"
//#include "trdata.h"
//#include "Algol7.h"
//#include "..\..\Monte\progress.h"
//#include "..\..\Monte\resource.h"
#include "ptySheet.h"
#include "Parse.h"
//#include "DialogParse.h"

class CSdiDoc : public CDocument
{
protected: // create from serialization only
	CSdiDoc();
	DECLARE_DYNCREATE(CSdiDoc)
	CptySheet Sheet;
	CString m_Filename1;
	CString m_Filename2;
	int RxnCycle;
	int m_Algol;
	bool m_zoom;//zoom for run
	bool p_zoom;//zoom for export
	int p_seed;
	
	
//	CDialogParse CDialogAv;
	//SET UP ALGORIRHM CLASS
//	ALGOL<TrData> Gillespie;
	
	TrData ptr;

// Attributes
public:
	void ReadFile();
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSdiDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CSdiDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	
// Generated message map functions
protected:
	//{{AFX_MSG(CSdiDoc)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	void GetData(const CString& filename);
	void ReadOutput(CString& cFile);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SDIDOC_H__F1215341_D16A_45A3_8EB7_D4185A96217B__INCLUDED_)
