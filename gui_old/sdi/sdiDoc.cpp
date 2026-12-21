// sdiDoc.cpp : implementation of the CSdiDoc class
//

#include "stdafx.h"
#include "sdi.h"
#include "ptySheet.h"
#include "sdiView.h"
#include "sdiDoc.h"
//#include ".\sdidoc.h"
//#include "..\..\Monte\Algol7.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSdiDoc

IMPLEMENT_DYNCREATE(CSdiDoc, CDocument)

BEGIN_MESSAGE_MAP(CSdiDoc, CDocument)
	//{{AFX_MSG_MAP(CSdiDoc)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSdiDoc construction/destruction

CSdiDoc::CSdiDoc():Sheet(""),m_zoom(FALSE),p_zoom(FALSE)
{
	// TODO: add one-time construction code here
	
//	CDialogAv.cFile1= " ";
//	CDialogAv.cFile2 = " ";

	Sheet.m_pg1.p_Filename1= " ";
	Sheet.m_pg1.p_Filename2 = " ";

	Sheet.m_pg2.m_cycle = 1;
	Sheet.m_pg2.m_Gillespie = 0;
	Sheet.m_pg2.m_seed = 0;
}

CSdiDoc::~CSdiDoc()
{

}

BOOL CSdiDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
((CEditView*)m_viewList.GetHead())->SetWindowText(NULL);
	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)
     m_zoom =FALSE;
	 p_zoom =FALSE;
	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CSdiDoc serialization

void CSdiDoc::Serialize(CArchive& ar)
{
		CEditView* pView = (CEditView*)m_viewList.GetHead();
	ASSERT_KINDOF(CEditView, pView);
	pView->SerializeRaw(ar);
	
	


}

/////////////////////////////////////////////////////////////////////////////
// CSdiDoc diagnostics

#ifdef _DEBUG
void CSdiDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CSdiDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSdiDoc commands

//DEL void CSdiDoc::OnFileOpen() 
//DEL {
//DEL 
//DEL //Sheet.DoModal();
//DEL //UpdateData();
//DEL 	static char BASED_CODE szFilter[] = 
//DEL 		"All Files (*.*)|*.*|C++ Files (*.cpp, *.h)"\
//DEL 		"|*.cpp;*.h||";
//DEL 	CFileDialog dlg(TRUE,NULL,m_Filename1,NULL,szFilter);
//DEL 	
//DEL 	if (dlg.DoModal() == IDOK)
//DEL 	{
//DEL 		m_Filename1 = dlg.GetPathName();
//DEL 	}
//DEL //	UpdateData(FALSE);
//DEL 
//DEL 		 // m_Filename1 = Sheet.m_pg1.p_Filename1;
//DEL 		  //m_Filename2 = Sheet.m_pg1.p_Filename2;
//DEL 
//DEL 	
//DEL 	
//DEL 
//DEL }

//DEL BOOL CSdiDoc::OnOpenDocument(LPCTSTR lpszPathName) 
//DEL {
//DEL 	if (!CDocument::OnOpenDocument(lpszPathName))
//DEL 		return FALSE;
//DEL 	
//DEL 	// TODO: Add your specialized creation code here
//DEL 		CSdiView* pView;
//DEL 		pView =Get
//DEL 	CFile	file(lpszPathName, CFile::modeRead);
//DEL 				CArchive ar(&file, CArchive::load);
//DEL 				pView->Serialize(ar);
//DEL 	
//DEL 				return TRUE;
//DEL }

void CSdiDoc::ReadFile()
{
	//reset data
	ptr.ReSet();
	GetData(m_Filename1);
		
}



void CSdiDoc::GetData(const CString& filename)
{
	
	
	try{	
std::string line;
	double step =0;		//step size
	double tmax =0;	//max time
	double T =0;		// initial temp
	double Beta =0;	// heating rate
	double v = 0;		// pre-exp 
	double Ea = 0;		// activation energy
	double M = 0, N = 0;
	int count = 0;


//buffers
	double dble_buffer = 0;
	long int int_buffer = 0;
	std::string buffer;
	std::ifstream Infile;
	Infile.open(filename);
while(std::getline(Infile, line))
	{
	
		if(line.find("rxn_sp")!=std::string::npos)
		{
		
				Infile>>M; //REACTIONS
				
				Infile>>N; //SPECIES
				
				//throw exceptions
if ((M || N) == 0) throw MatrixEx(MTX_ZERODIM);				
				ptr.add_no_rxn(static_cast<int>(M));
				ptr.add_no_species(static_cast<int>(N));	
		}

// allocate memory
		
	for (int i = 0 ; i < ptr.get_number_of_rxn(); i++) //variable from base class
		{
			
			ptr.TReact.push_back(new DrReaction);
			if (ptr.TReact[i]==NULL) throw MatrixEx(MTX_ALLOC);
		}

		if(line.find("initial_parm")!=std::string::npos)
		{
		
				Infile>>tmax;
				Infile>>step;
				if (tmax <= 0) throw MatrixEx(MTX_TIME);
				if (step <= 0) throw MatrixEx(MTX_STEP);
				ptr.add_t_max(tmax);
				ptr.add_step(step);
				
		}


	if(line.find("initial_conditions")!=std::string::npos)
	{
			//read the line
	
		for(count =0;count < N; count++)
		{	
				Infile>>buffer;
				Infile>>dble_buffer;
				if (dble_buffer < 0) throw MatrixEx(MTX_COUNT);
				ptr.add_names(buffer);		
				ptr.add_XN(dble_buffer);
		}
			

	}
	if(line.find("rate_constant")!=std::string::npos)
	{
			//read the line
		for(count = 0 ;count < M; count++)
		{			
				Infile>>dble_buffer;
				//initialize both CM and AM
				ptr.add_CM(dble_buffer);
				ptr.Int_AM(dble_buffer);
				ptr.TReact[count]->add_k(dble_buffer);
				
		}
	}
		

	if(line.find("temp_parm")!=std::string::npos)
	{

		ptr.tflag(true); //logical yes

			for(count = 0 ;count < M; count++)
			{				
				ptr.TReact[count]->add_varT(true);
			}
		Infile>>T>>Beta;
		//std::cout<<T<<Beta<<std::endl;
		if (T < 0) throw MatrixEx(MTX_TEMP);
		if (Beta < 0) throw MatrixEx(MTX_HRATE);
		ptr.add_temp(T);
		ptr.add_hrate(Beta);

	}
	if(line.find("v_constant")!=std::string::npos)
	{
		for(count = 0 ;count < M; count++)
		{			
				
				Infile>>v>>Ea;
				if (v < 0) throw MatrixEx(MTX_V);
				if (Ea < 0) throw MatrixEx(MTX_EA); 
				//std::cout<<v<<std::endl;
				//std::cout<<Beta<<std::endl;
				ptr.TReact[count]->add_mu(v);
				ptr.TReact[count]->add_energy(Ea);
				dble_buffer= v*exp(-Ea/(T));
				//initialize both CM and AM
				ptr.add_CM(dble_buffer);
				ptr.Int_AM(dble_buffer);
				
				//add_AM(count);
				//std::cout<<CM[count]<<std::endl;
				//Add reaction rate constant
				ptr.TReact[count]->add_k(dble_buffer);
		}
	}

	if(line.find("reaction")!=std::string::npos)
	{
			//read the line
		for(count =0; count < M; count++)
		{
				//grab the whole line and input it into the buffer
				std::getline(Infile, buffer);
				//Names private member variable
				ptr.parse(buffer,count);
		}

	}

	}

//close data file
	Infile.close();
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

void CSdiDoc::ReadOutput(CString& cFile)
{
//read in data file
	CString  Filename1=Sheet.m_pg1.p_Filename2;//output filename
	std::string line; //string buffer
	//clear buffer
	std::vector<std::string> vin; //output array

	Parse DataFile; //calculate average, etc
	std::ifstream Infile;
	Infile.open(Filename1);
	//read text file 
	while(std::getline(Infile, line))
	{
	vin.push_back(line);
	}
		Infile.close();
//read in vector string of simulation run
		DataFile.ReadFile(vin);
		DataFile.Calculate();
//		open and write to output file
std::ofstream fout(cFile,std::ios::out|std::ios::trunc);
		DataFile.Output(fout);
		fout.close();


}
