// monte_dll.h : main header file for the MONTE_DLL DLL
//

#if !defined(AFX_MONTE_DLL_H__E857241A_70F7_4132_94FC_A7E38E7C109B__INCLUDED_)
#define AFX_MONTE_DLL_H__E857241A_70F7_4132_94FC_A7E38E7C109B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CMonte_dllApp
// See monte_dll.cpp for the implementation of this class
//

class CMonte_dllApp : public CWinApp
{
public:
	CMonte_dllApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMonte_dllApp)
	//}}AFX_VIRTUAL

	//{{AFX_MSG(CMonte_dllApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MONTE_DLL_H__E857241A_70F7_4132_94FC_A7E38E7C109B__INCLUDED_)
