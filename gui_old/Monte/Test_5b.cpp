#include "stdafx.h"
#include "test5.h"



//constructors
data::data()
:number_of_rxn(0), number_of_sp(0), count_n(0),
t_inc(0),t_max(0),flag(true),A0(0),t_time(0) 

{
// initialize private member functions
//reserve memory for the vector arrays
//CM.reserve(MAX_SIZE);
//XN.reserve(MAX_SIZE);
//AM.reserve(MAX_SIZE);

}

//contructor
data::data(int count_rxn, int count_sp)
:number_of_rxn(count_rxn), number_of_sp(count_sp), count_n(0),
t_inc(0),t_max(0),flag(true),A0(0),t_time(0)  
{
// initialize private member functions
//reserve memory for the vector arrays
//CM.reserve(count_rxn);
//AM.reserve(count_rxn);
//XN.reserve(count_sp);

}



data::data(const data& rhs)
{

	number_of_rxn = rhs.number_of_rxn;		//number of reactions
	number_of_sp = rhs.number_of_sp;		// number of different reaction species
    count_n = rhs.count_n;			//countering loop
    flag = rhs.flag;				// true/false flag to terminate rxn
	t_inc = rhs.t_inc;			// time increment
	t_max = rhs.t_max;			// max time
	A0 = rhs.A0;              // total propensity function
	t_time = rhs.t_max;

	int i;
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



}
	


data& data:: operator=(const data& rhs)
{
	
if (this==&rhs) return *this;
	number_of_rxn = rhs.number_of_rxn;		//number of reactions
	number_of_sp = rhs.number_of_sp;		// number of different reaction species
    count_n = rhs.count_n;			//countering loop
    flag = rhs.flag;				// true/false flag to terminate rxn
	t_inc = rhs.t_inc;			// time increment
	t_max = rhs.t_max;			// max time
	A0 = rhs.A0;              // total propensity function
	t_time = rhs.t_max;
	int i;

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

return *this;

}







int data::get_count() const
{
return count_n;
}



// member functions for the number of rxns, M.
double data::get_A0(const int& index)
{
	// initialize the counter
		double sum=0;

	for(int i=0;i<index;i++)
	{
	//calculate the sum explicitly
             sum+=AM[i];
	}
			 //Calculate A0
		A0=sum;	
          //return sum;
		return A0;
		
}

void data::add_AM()
{

for(int i=0;i<number_of_rxn;i++)
	//calculate the sum explicitly
	 {
             //AM[i]=(double)CM[i];
             //AM[i]=(double)XN[i]*CM[i];
			 AM[i]=XN[i]*CM[i];
     }
}


void data::add_AM(const int& index)
{

AM[index]=XN[index]*CM[index];
}

void data::Int_AM(const double& propensity)
{

AM.push_back(propensity);

}

void data::add_CM(const double& score_CM)
{
CM.push_back(score_CM);
//number_of_rxn++;

}



double data::get_AM(const int& index_AM)
{
	 
		return AM[index_AM];


	/*
	if(index_AM<=number_of_rxn)
	{
		return AM[index_AM];
	}
	else
	{
		return false;
	}
	*/
}


void data::set_count(const int& counter)

{

count_n=counter;
}

void data::getsum_XN(const double& value2, double* sum2)
{
		double sum=0;
	

	for(int i=0;i<value2;i++)
	sum+=XN[i];
	// total number
	*sum2=sum;
}



//Member functions for XN, the individual reaction species
void data::add_XN(const double& score_XN)
{
	XN.push_back(score_XN);
//	number_of_sp++;
}



 double data::get_XN(int& index_XN) const
{
	
		return XN[index_XN];
	
	 //throw exception
	/*
	if(index_XN<=number_of_sp)
	{
		return XN[index_XN];
	}
	else
	{
		return false;
	}
	*/

}



void data::change_X(const int& value3)
{
	
//A->B->C->D
// (0) A->B    XA=XA-1; XB=XB+1
// (1) B->C    XB=XB-1; XC=XC+1
// (2) C->D    XC=XC-1; XD=XD+1
// NET RXN A->D
// test for the end of the loop
	
	int i=value3-1;
    
		while (1)
	{ 
		 if (i==value3)
			 break;
		 XN[i]+=-1;
		 if (XN[i]<0)
			 flag=false; //termination
         XN[++i]+=+1;
		    if (XN[i]<0)
			 flag=false; //termination
		 
	}

}


bool data::get_flag() const // returns true/false
 {
  return flag;

 }

void data::set_flag(bool b_Flag) 
 {
  flag = b_Flag;
 }


// format output
void data::print(std::ostream& os) const
{

	os.setf(std::ios::left,std::ios::adjustfield);
os.precision(4);
os.width(10);
}

// destructor
data::~data()
{

}


void data::add_t_max(const double &t_index)
{
t_max=t_index;
}

double data::get_t_max() const
{
return t_max;
}


void data::add_t_inc(const double &inc_index)
{
t_inc=inc_index;
}

double data::get_t_inc()
{
return t_inc;
}

int data::get_number_of_sp() const
{
return number_of_sp;

}

int data::get_number_of_rxn() const
{
return number_of_rxn;

}






void data::add_no_rxn(int M)
{

if (M <= 0) throw MatrixEx(MTX_ZERODIM);
	number_of_rxn=M;
	//throw exception here
	
			
}

void data::add_no_species(int N)
{
	if (N <= 0) throw MatrixEx(MTX_ZERODIM);
number_of_sp=N;
//	throw exception here
	
}


void data::add_time(double time) 
{
t_time = time;
}


double data::get_time() const
{
	return t_time;
}