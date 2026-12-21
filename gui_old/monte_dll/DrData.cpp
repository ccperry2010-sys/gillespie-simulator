// DrData.cpp: implementation of the DrData class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "DrData.h"
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

DrData::DrData():rxncount(0)
{
//Names.reserve(MAX_SIZE);
//React.reserve(MAX_SIZE);
/*
for (int i = 0 ; i < MAX_SIZE; i++)
	{
			React.push_back(new Reaction);
	}
*/

}

DrData::DrData(int c_M,int c_N):data(c_M,c_N),
rxncount(0)
{

/*
for (int i = 0 ; i < MAX_SIZE; i++)
	{
		//React[i] = new Reaction;
		React.push_back(new Reaction);
	}
*/
//Names.reserve(MAX_SIZE);
//React.reserve(MAX_SIZE);
  
}


DrData::DrData(const DrData& rhs)
{
	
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
React.clear();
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



for (i = 0 ; i < rhs.get_number_of_rxn(); i++)
	{
			
		React.push_back(new Reaction);
		React[i] = rhs.React[i];

	}


for (i = 0 ; i < rhs.Names.size(); i++)
	{
		
		Names.push_back(rhs.Names[i]);

	}



}
	

DrData& DrData:: operator=(const DrData& rhs)
{

//	(*(data*)this) =(rhs);
if (this==&rhs) return *this;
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
Names.clear();
React.clear();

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
	
	 

for (i = 0 ; i < rhs.get_number_of_rxn(); i++)
	{
		React.push_back(new Reaction);
		React[i] = rhs.React[i];

	}




for (i = 0 ; i < rhs.Names.size(); i++)
	{
		
		Names.push_back(rhs.Names[i]);

	}




return *this;

}


// end of comment of operators out




DrData::~DrData()
{
	/*
	for (int i = 0 ; i < React.size(); i++)
	{
		delete  React[i];


	}

*/
	React.clear();


}




// change populations
void DrData::change_X(const int& value3) 
{

int count = value3 - 1 ;
//count should not be less than zero
if (count >=0)
	{
		flag = React[count]->change_X(XN);
	}
	else
	{
		flag = false;
	}
}





	
// create array of rxn combinations
	
void DrData::add_AM()
{


for(int i=0;i < get_number_of_rxn() ;i++)
	//calculate the sum explicitly
	 {
				//use reaction class to get AM 
		AM[i] = React[i]->get_AM(XN);
     }

}


void DrData::add_AM(const int& index)
{
AM[index] = React[index]->get_AM(XN);

}




void DrData::add_step(double step_size)
{

double increment;
increment=get_t_max()/(step_size);
add_t_inc(increment); 

}



void DrData::add_set(int val, std::vector<int>& coeff)
{
	//std::vector<int> affects;
	sets affects,depends,inter;
	int i;
	int count = get_number_of_rxn();
	//populate the node using set class

	React[val]->getAffects(affects);
	//React[val]->getDepends(depends);
	


	//add self edge
	//inter = affects * depends;  //check 
	//inter.print();	
	//coeff.push_back(val);
	
	

		i = val + 1 ;
		while(i < count)
		{
		 	
				React[i]->getDepends(depends);
				inter = affects * depends;  //check 
				
	
			if(inter.cardinality() > 0)
				{
					//inter.print();
					//std::cout<<i;
					coeff.push_back(i);		
				}
			// increment here so the counting is right
			i++;
		}
	

		//loop backward
		
		i = val-1;
		while( i > 0)
		{
		//decrease loop	here so the counting is right	
			
			React[i]->getDepends(depends);
			inter = affects * depends;  //check 
				i--;
			//int j = i-1;
			if(inter.cardinality() > 0)
				{
				
					//inter.print();
					//std::cout<<j;	
					coeff.push_back(i);
				}
		
		}

	//std::cout<<std::endl;


}

bool DrData::add_set(int aff,int dep)
{
		sets affects,depends,inter;
	
		//populate the node using set class
	  React[aff]->getAffects(affects);
	  React[dep]->getDepends(depends);
	  inter = affects * depends;  
		inter.print();//check 
	  if(inter.cardinality() > 0) return true;
	  else
		  return false;


}

void DrData::names(std::ostream& os) const
{
		os<<"time";
		os<<"\t"<<"temp"<<"\t";

	for(int i=0;i< Names.size();i++)
	{
			  //os.width(20);
              os<<Names[i]<<"\t";
	}
	os<<std::endl;
}

void DrData::add_names(const std::string& name)
{
	Names.push_back(name);
}
