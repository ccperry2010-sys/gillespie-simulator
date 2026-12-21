// monte_dll.h : main header file for the monte_dll DLL
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols


// Cmonte_dllApp
// See monte_dll.cpp for the implementation of this class
//

class Cmonte_dllApp : public CWinApp
{
public:
	Cmonte_dllApp();

// Overrides
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
