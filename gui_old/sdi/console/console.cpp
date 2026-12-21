// console.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "console.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// The one and only application object

CWinApp theApp;

using namespace std;

void GetData(TrData* ptr, const string& filename)
{
	
	
	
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
	Infile.open(filename.c_str());
while(std::getline(Infile, line))
	{
	
		if(line.find("rxn_sp")!=std::string::npos)
		{
		
				Infile>>M; //REACTIONS
				
				Infile>>N; //SPECIES
				
				//throw exceptions
if ((M || N) == 0) throw MatrixEx(MTX_ZERODIM);				
				ptr->add_no_rxn(static_cast<int>(M));
				ptr->add_no_species(static_cast<int>(N));	
		}

// allocate memory
		
	for (int i = 0 ; i < ptr->get_number_of_rxn(); i++) //variable from base class
		{
			
			ptr->TReact.push_back(new DrReaction);
			if (ptr->TReact[i]==NULL) throw MatrixEx(MTX_ALLOC);
		}

		if(line.find("initial_parm")!=std::string::npos)
		{
		
				Infile>>tmax;
				Infile>>step;
				if (tmax <= 0) throw MatrixEx(MTX_TIME);
				if (step <= 0) throw MatrixEx(MTX_STEP);
				ptr->add_t_max(tmax);
				ptr->add_step(step);
				
		}


	if(line.find("initial_conditions")!=std::string::npos)
	{
			//read the line
	
		for(count =0;count < N; count++)
		{	
				Infile>>buffer;
				Infile>>dble_buffer;
				if (dble_buffer < 0) throw MatrixEx(MTX_COUNT);
				ptr->add_names(buffer);		
				ptr->add_XN(dble_buffer);
		}
			

	}
	if(line.find("rate_constant")!=std::string::npos)
	{
			//read the line
		for(count = 0 ;count < M; count++)
		{			
				Infile>>dble_buffer;
				//initialize both CM and AM
				ptr->add_CM(dble_buffer);
				ptr->Int_AM(dble_buffer);
				ptr->TReact[count]->add_k(dble_buffer);
				
		}
	}
		

	if(line.find("temp_parm")!=std::string::npos)
	{

		ptr->tflag(true); //logical yes

			for(count = 0 ;count < M; count++)
			{				
				ptr->TReact[count]->add_varT(true);
			}
		Infile>>T>>Beta;
		//std::cout<<T<<Beta<<std::endl;
		if (T < 0) throw MatrixEx(MTX_TEMP);
		if (Beta < 0) throw MatrixEx(MTX_HRATE);
		ptr->add_temp(T);
		ptr->add_hrate(Beta);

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
				ptr->TReact[count]->add_mu(v);
				ptr->TReact[count]->add_energy(Ea);
				dble_buffer= v*exp(-Ea/(T));
				//initialize both CM and AM
				ptr->add_CM(dble_buffer);
				ptr->Int_AM(dble_buffer);
				
				//add_AM(count);
				//std::cout<<CM[count]<<std::endl;
				//Add reaction rate constant
				ptr->TReact[count]->add_k(dble_buffer);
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
				ptr->parse(buffer,count);
		}

	}

	}

//close data file
	Infile.close();

}


int _tmain(int argc, TCHAR* argv[], TCHAR* envp[])
{
	int nRetCode = 0;

	// initialize MFC and print and error on failure
	if (!AfxWinInit(::GetModuleHandle(NULL), NULL, ::GetCommandLine(), 0))
	{
		// TODO: change error code to suit your needs
		cerr << _T("Fatal Error: MFC initialization failed") << endl;
		nRetCode = 1;
	}
	else
	{
		// TODO: code your application's behavior here.
		string filename1;
		string filename2;
		TrData ptr;

		NextReaction<TrData> NxtRxn;
		cout<<"enter input filename"<<endl;
		cin>>filename1;
		GetData(&ptr, filename1);
		cout<<"enter output filename"<<endl;
			cin>>filename2;
		ofstream out(filename2.c_str(),std::ios::out|std::ios::trunc);
		
	
		NxtRxn.GB_run(&ptr, out);
		out.close();
		
		
		CString strHello;
		strHello.LoadString(IDS_HELLO);
		cout << (LPCTSTR)strHello << endl;
;
	}

	
	return nRetCode;
}


