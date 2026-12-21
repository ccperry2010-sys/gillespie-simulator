// Parse.cpp : implementation file
//

#include "stdafx.h"
//#include "ParseRxn.h"
#include "Parse.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Parse

IMPLEMENT_DYNCREATE(Parse, CDocument)

Parse::Parse():Array(0),Cycle(0),Column(0),Mean(0),Row(0),Sigma(0),
TimeTemp(0)
{

}

BOOL Parse::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
	return TRUE;
}

Parse::~Parse()
{
}


BEGIN_MESSAGE_MAP(Parse, CDocument)
	//{{AFX_MSG_MAP(Parse)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Parse diagnostics

#ifdef _DEBUG
void Parse::AssertValid() const
{
	CDocument::AssertValid();
}

void Parse::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// Parse serialization

void Parse::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// Parse commands

void Parse::ReadFile(std::vector<std::string>&in)
{
	//1. find header files read
	//loop and read in files
		double Buffer;
		std::string sBuffer;
//read in header names
			std::istringstream si(in[0]);
						while(si>>sBuffer)
						{
							//std::cout<<sBuffer;
							Name.push_back(sBuffer);
							Column++;
							
						}
		
		
	for (std::vector<std::string>::iterator i = in.begin(); i!=in.end();
			i++)
			{
				
					if(i->find("time"))
					{
					 //std::cout<<*i<<std::endl;
					
					std::istringstream si(*i);
					//read in time and temp
					si>>Buffer;
					TimeTemp.push_back(Buffer);
					si>>Buffer;
					TimeTemp.push_back(Buffer);
					 while(si>>Buffer)
						{  
						    Array.push_back(Buffer);
						//	std::cout<<Buffer<<"\t";
						}
						//	 std::cout<<std::endl;
							


					}
				else
				{
					 Cycle++;
				}
				
			
			}
			Row = Array.size()/(Cycle*(Column-2));
		
			

			//std::cout<<Row<<"\t"<<Array.size()<<std::endl;
			Calculate();

}

void Parse::Calculate()
{
	//size of the array
	 int size = Row*(Column-2);
	 int xCount=0, Count=0;
	
	// std::vector<double> sum(size);

		Mean.resize(size);
		Sigma.resize(size);

		for(int k = 0; k < size;k++)
		{ 
			
			MeanVar(k, Mean[k],Sigma[k]);
		}


	

}

void Parse::Output(std::ostream& fout)
{
	int xCount=0; 

  for (unsigned z = 0 ; z < 2; z++)
	    fout<<Name[z]<<"\t";
  //continue
	for (z = 2 ; z < Name.size(); z++)
	    fout<<Name[z]<<"\t"<<Name[z]<<"_sigma"<<"\t";

//new line
	fout<<std::endl;
	//output 	
	  	
    	
	
		for(int j = 0; j < Row; j++)
		{	
			//write the column time and temp
		 
			for(z=0; z < 2; z++)
			{
				fout<<TimeTemp[2*j+z]<<"\t";
	
			}
			
			for(int k = 0; k < (Column-2); k++)
			{
				xCount = j*(Column-2) + k;
				fout<<Mean[xCount]<<"\t";
				fout<<Sigma[xCount]<<"\t";
			}
			
			fout<<std::endl;
			//std::cout<<Mean.size()<<"\n";;
		}		
		
		


}

void Parse::MeanVar(int Count, double& mean, double& SD)
{
        double sum = 0, sumx=0, index=0;
		double meanX =0;
        double wt =0;
		int xCount = 0;
		int size = Row*(Column-2);
		//put cycle here
		for(int j = 0; j < Cycle;j++)
		{ 
			  xCount= j*size + Count; 
			  //std::cout<<xCount<<std::endl;
			   index = static_cast<double>(j+1);
		        sum = Array[xCount];
			    sumx = Array[xCount]*Array[xCount];
			   //sum+= Array[xCount];
			   //sumx+= Array[xCount]*Array[xCount];
				//meanX = sumx/index;
               mean = mean + (sum - mean)/index;
               //meanX = sumx/index;
			   meanX = meanX + (sumx-meanX)/index;
               SD = sqrt(meanX-mean*mean);
		     
	
		}
		
}
