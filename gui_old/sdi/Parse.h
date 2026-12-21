#if !defined(AFX_PARSE_H__00C22AA7_6FD5_4EE1_B733_6E2AA148AFCE__INCLUDED_)
#define AFX_PARSE_H__00C22AA7_6FD5_4EE1_B733_6E2AA148AFCE__INCLUDED_

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
//#include <valarray>                 // for valarray
#include <cmath>      
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Parse.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// Parse document

//create 2-d array
typedef std::vector<double> pDmatrix;
class Parse : public CDocument
{
protected:
	           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(Parse)

// Attributes
public:
Parse();
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Parse)
	public:
	virtual void Serialize(CArchive& ar);   // overridden for document i/o
	protected:
	virtual BOOL OnNewDocument();
	//}}AFX_VIRTUAL

// Implementation
public:
	void MeanVar(int Count, double& mean, double& SD);
	void Output(std::ostream& fout);
	void Calculate();
	void ReadFile(std::vector<std::string>& in);
	virtual ~Parse();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	int Cycle;
	int Row;
	int Column;
	std::vector<std::string> Name;
	pDmatrix TimeTemp;
	pDmatrix Mean;
	pDmatrix Sigma;
	pDmatrix Array;

	//{{AFX_MSG(Parse)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PARSE_H__00C22AA7_6FD5_4EE1_B733_6E2AA148AFCE__INCLUDED_)
