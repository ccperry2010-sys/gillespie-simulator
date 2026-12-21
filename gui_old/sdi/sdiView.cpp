// sdiView.cpp : implementation of the CSdiView class
//

#include "stdafx.h"
#include "sdi.h"
#include "sdiDoc.h"
#include "sdiView.h"
//#include ".\sdiview.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSdiView

IMPLEMENT_DYNCREATE(CSdiView, CEditView)

BEGIN_MESSAGE_MAP(CSdiView, CEditView)
    ON_MESSAGE(WM_GOODBYE, OnGoodbye)
	//{{AFX_MSG_MAP(CSdiView)
	ON_COMMAND(ID_FILE_OPEN, OnFileOpen)
	ON_COMMAND(ID_RUN, OnRun)
	ON_UPDATE_COMMAND_UI(ID_RUN, OnUpdateRun)
	//}}AFX_MSG_MAP
	// Standard printing commands
	
	ON_COMMAND(ID_FILE_PRINT, CEditView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CEditView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CEditView::OnFilePrintPreview)
	ON_COMMAND(ID_Menu32779, OnMenu32779)
	ON_UPDATE_COMMAND_UI(ID_Menu32779, OnUpdateMenu32779)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSdiView construction/destruction

CSdiView::CSdiView()
{
	// TODO: add construction code here
	modelss = new CPrgDialog(this);
//	CDialogAv =new CDialogParse(this);
	
}

CSdiView::~CSdiView()
{
	delete modelss;
//	delete CDialogAv;
}

BOOL CSdiView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
BOOL bPreCreated = CEditView::PreCreateWindow(cs);
	cs.style &= ~(ES_AUTOHSCROLL|WS_HSCROLL);	//
	return bPreCreated;
}

/////////////////////////////////////////////////////////////////////////////
// CSdiView drawing

void CSdiView::OnDraw(CDC* pDC)
{
	CSdiDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	// TODO: add draw code for native data here
}

/////////////////////////////////////////////////////////////////////////////
// CSdiView printing

BOOL CSdiView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CSdiView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CSdiView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

/////////////////////////////////////////////////////////////////////////////
// CSdiView diagnostics

#ifdef _DEBUG
void CSdiView::AssertValid() const
{
	CEditView::AssertValid();
}

void CSdiView::Dump(CDumpContext& dc) const
{
	CEditView::Dump(dc);
}

CSdiDoc* CSdiView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSdiDoc)));
	return (CSdiDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSdiView message handlers

void CSdiView::OnFileOpen() 
{
	try {
	CSdiDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (pDoc->Sheet.DoModal()==IDOK)
		{
	//get info from property 
		pDoc->m_Filename1 = pDoc->Sheet.m_pg1.p_Filename1;
		pDoc->m_Filename2 = pDoc->Sheet.m_pg1.p_Filename2;

		pDoc->RxnCycle = pDoc->Sheet.m_pg2.m_cycle;
		pDoc->m_Algol = pDoc->Sheet.m_pg2.m_Gillespie;
		pDoc->p_seed = pDoc->Sheet.m_pg2.m_seed;
	//open document
		pDoc->OnOpenDocument(pDoc->m_Filename1);
		pDoc->m_zoom =TRUE;	
	//readfile into memory
	

		}
//read data file
	}
	catch(CFileException* e)
	{
		if (e->m_cause==CFileException::fileNotFound)
			AfxMessageBox("File not found");
		e->Delete();
	}
	catch(CException* e)
	{
		AfxMessageBox("Something went wrong");
		e->Delete();
	}

}



LRESULT CSdiView::OnGoodbye(WPARAM wParam, LPARAM lParam)
{
		
	
	m_nCount = nMaxCount;

	return 0L;
}

void CSdiView::OnRun() 
{
	// TODO: Add your command handler code here
	CSdiDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	try{
	// TODO: Add your command handler code here
	MSG message;
	
//enable
	// readfile
	pDoc->ReadFile();
	pDoc->m_zoom =TRUE;
//generate objects
	NextReaction<TrData> NxtRxn;
	

	modelss->Create();
	modelss->ShowWindow(SW_SHOW);
//CProgressCtrl* pBar = (CProgressCtrl*)modelss->GetDlgItem(IDC_PROGRESS2);

	//CHOSE THE ALGORITHM
	int CHECK = 0;
	int pseed = pDoc->p_seed; //reaction seed


//output stream
	std::ofstream out(pDoc->m_Filename2,std::ios::out|std::ios::trunc);

	//add seed
	nMaxCount = pDoc->RxnCycle;
	NxtRxn.add_seed(pseed); 
//Gillespie.add_seed(pseed); 
	for (m_nCount =0; m_nCount < nMaxCount;m_nCount++)
	{
		   
	//allow user to interupt calc
			if (::PeekMessage(&message,NULL,0,0,PM_REMOVE))
			{
			::TranslateMessage(&message);
			::DispatchMessage(&message);
			}

		TrData mc;
		mc = pDoc->ptr;
		//NxtRxn.add_seed(seed++);//increment seed for each run 
		pDoc->ptr.names(out);
 //initialize variables
	int CHECK = pDoc->m_Algol;
	
			if(CHECK)
			{
				NxtRxn.GB_run(mc, out,modelss);
			}
			else
				NxtRxn.run(mc, out,modelss);
		

	}

	modelss->DestroyWindow();
out.close();

AfxMessageBox("finished");

pDoc->p_zoom =TRUE;	//enable window

} //try block
	catch(CFileException* e)
	{
		if (e->m_cause==CFileException::fileNotFound)
			AfxMessageBox("File not found");
		e->Delete();
	}
	catch(CException* e)
	{
		AfxMessageBox("Something went wrong");
		e->Delete();
	}

	


}

void CSdiView::OnUpdateRun(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
		CSdiDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);	
	pCmdUI->Enable(pDoc->m_zoom);
	
}



void CSdiView::OnMenu32779()
{
	// TODO: Add your command handler code here
CSdiDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

CString  Filename2;//exported filename
//vector of input file

static char BASED_CODE szFilter[] = 
 		"All Files (*.*)|*.*|Text (*.txt)"\
		"|*.txt|Monte Carlo (.mc)|*.mc)||";
CFileDialog dlg(FALSE,NULL,Filename2,NULL,szFilter);
//	CFileDialog dlg(FALSE);
	if(dlg.DoModal()==IDOK)
	{
		Filename2=dlg.GetPathName();
		//FileOpen =TRUE;
		UpdateData(FALSE);

	}
	//call function
pDoc->ReadOutput(Filename2);

}

void CSdiView::OnUpdateMenu32779(CCmdUI *pCmdUI)
{
	// TODO: Add your command update UI handler code here
CSdiDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);	
	pCmdUI->Enable(pDoc->p_zoom);

}
