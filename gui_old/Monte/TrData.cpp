// TrData.cpp: implementation of the TrData class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "TrData.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

TrData::TrData():hrate(0),Tflag(false),t_temp(298)
{
//	TReact.reserve(MAX_SIZE);
}

TrData::~TrData()
{
	TReact.clear();
	/*
	for (int i = 0 ; i < TReact.size(); i++)
	{
		delete  TReact[i];


	}
	*/

}




TrData::TrData(const TrData& rhs)
{

	hrate = rhs.hrate;
	t_temp = rhs.t_temp;
	Tflag = rhs.Tflag;

	number_of_rxn = rhs.number_of_rxn;		//number of reactions
	number_of_sp = rhs.number_of_sp;		// number of different reaction species
    count_n = rhs.count_n;			//countering loop
    flag = rhs.flag;				// true/false flag to terminate rxn
	t_inc = rhs.t_inc;			// time increment
	t_max = rhs.t_max;			// max time
	A0 = rhs.A0;              // total propensity function
	t_time = rhs.t_max;
	rxncount = rhs.rxncount;

	int i;
// delete pointer
	TReact.clear();

	Names.clear();
	AM.clear();
	CM.clear();
	XN.clear();
	
		for (i = 0 ; i < rhs.get_number_of_rxn(); i++)
	{
		AM.push_back(rhs.AM[i]);
		CM.push_back(rhs.CM[i]);
	}


	for (i = 0 ; i < rhs.get_number_of_sp(); i++)
	{
		XN.push_back(rhs.XN[i]);
	}	
for (i = 0 ; i < rhs.Names.size(); i++)
	{
		
		Names.push_back(rhs.Names[i]);
	}


for (i = 0 ; i < rhs.get_number_of_rxn(); i++)
	{
		TReact.push_back(new DrReaction);
		//TReact[i] = new DrReaction;
		 TReact[i] = rhs.TReact[i];

	}


}
	

TrData& TrData:: operator=(const TrData& rhs)
{
	
if (this==&rhs) return *this;
	hrate = rhs.hrate;
	t_temp = rhs.t_temp;
	Tflag = rhs.Tflag;

	int i;
// delete pointer
	TReact.clear();

Names.clear();

	AM.clear();
	CM.clear();
	XN.clear();
	

	number_of_rxn = rhs.number_of_rxn;		//number of reactions
	number_of_sp = rhs.number_of_sp;		// number of different reaction species
    count_n = rhs.count_n;			//countering loop
    flag = rhs.flag;				// true/false flag to terminate rxn
	t_inc = rhs.t_inc;			// time increment
	t_max = rhs.t_max;			// max time
	A0 = rhs.A0;              // total propensity function
	t_time = rhs.t_max;
	rxncount = rhs.rxncount;		


		for (i = 0 ; i < rhs.get_number_of_rxn(); i++)
	{
		AM.push_back(rhs.AM[i]);
		CM.push_back(rhs.CM[i]);
	}


	for (i = 0 ; i < rhs.get_number_of_sp(); i++)
	{
		XN.push_back(rhs.XN[i]);
	}	
for (i = 0 ; i < rhs.Names.size(); i++)
	{
		
		Names.push_back(rhs.Names[i]);

	}
	

for (i = 0 ; i < rhs.get_number_of_rxn(); i++)
	{
		TReact.push_back(new DrReaction);
		TReact[i] = rhs.TReact[i];

	}

return *this;

}




// end of comment lines

TrData::TrData(int c_m, int c_n):DrData(c_m,c_n),
hrate(0),Tflag(false), t_temp(298)
{	
	
//			TReact.reserve(MAX_SIZE); 
}



// create array of rxn combinations
void TrData::add_AM()
{
	

	for(int i=0;i < get_number_of_rxn() ;i++)
	//calculate the sum explicitly
	 {
		//input temp
		TReact[i]->add_temp(t_temp);
		//use reaction class to get AM 
		AM[i] = TReact[i]->get_AM(XN);
     }		
		
		
		
}

void TrData::parse(std::string buff,int count)
{
//Names.push_back(buff);
	TReact[count]->parse(buff,Names);
}


void TrData::add_AM(const int& index) //overloaded
{




	TReact[index]->add_temp(t_temp);
		//use reaction class to get AM 
		AM[index] = TReact[index]->get_AM(XN);

}



void TrData::change_X(const long int& value3) 
{

int count = value3 - 1 ;
//count should not be less than zero
if (count >=0)
	{
		flag = TReact[count]->change_X(XN);
	}
	else
	{
		flag = false;
	}
}


void TrData::add_set(int val, std::vector<int>& coeff)
{
	sets<int> affects,depends,inter;
	int i =0;
	int count = get_number_of_rxn();
	//populate the node using set class

	TReact[val]->getAffects(affects);
	//React[val]->getDepends(depends);
	

		for(i=0; i < count;i++)
		{
		 	
			if(i!=val)
			{
				TReact[i]->getDepends(depends);
				inter = affects * depends;  //check 
				
	//inter.print();
			if(inter.cardinality()>0)
				{
					
					//std::cout<<i;
					coeff.push_back(i);		
				}
			}
		}
	


}

double TrData::get_temp()
{

	return t_temp;
}

void TrData::add_hrate(double beta)
{
hrate = beta;
}

void TrData::add_temp(double temp)
{
t_temp = temp;//initial temp
}

double TrData::get_hrate()
{
	return hrate;
}


void TrData::add_time(double time) 
{
	t_time = time; //time


		 

}


void TrData::tflag(bool flag)
{
Tflag = flag;
}

/*
void TrData::SimRun(std::ofstream& fout)
{
   NxtRxn.run(*this,fout);
}
*/

void TrData::ReSet()
{
	number_of_rxn = 0;		//number of reactions
	number_of_sp = 0;		// number of different reaction species
    count_n = 0;			//countering loop
    flag = true;				// true/false flag to terminate rxn
	t_inc = 0;			// time increment
	t_max = 0;			// max time
	A0 = 0;              // total propensity function
	t_time = 0;
	
	rxncount = 0;



	TReact.clear();

	Names.clear();
	AM.clear();
	CM.clear();
	XN.clear();
	

}
