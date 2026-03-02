// EM1109BV_FT_ENG.h : main header file for the TEST DLL
//

#if !defined(AFX_TEST_H__A6F24CC6_4A1A_11D5_A108_5254AB1A9005__INCLUDED_)
#define AFX_TEST_H__A6F24CC6_4A1A_11D5_A108_5254AB1A9005__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CTESTApp
// See EM1109BV_FT_ENG.cpp for the implementation of this class
//

class CTESTApp : public CWinApp
{
public:
	CTESTApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTESTApp)
	//}}AFX_VIRTUAL

	//{{AFX_MSG(CTESTApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TEST_H__A6F24CC6_4A1A_11D5_A108_5254AB1A9005__INCLUDED_)
