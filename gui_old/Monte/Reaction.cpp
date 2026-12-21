// Reaction.cpp: implementation of the Reaction class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "Reaction.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

Reaction::Reaction():Rate(1)
{

}

Reaction::~Reaction()
{

}





//changes the concentration
bool Reaction::change_X(std::vector<double>& XN)
{

int size = LeftSp.size(); //Left side
int Rsize = RightSp.size(); //Right side

/* create  flag that if the conc on RHS is zero 
there is no incrementation on the rhs
e.g.
 A ->B  if A = 0; Bin = B final
*/

bool flag;

//change lhs

  for(int i = 0; i < size; i++)
		{

flag = false;
				if (XN[LeftSp[i]] > 0)
				{
				
				  if(LeftCoeff[i]==0) 
					XN[LeftSp[i]]+=-1;
				  else
				    XN[LeftSp[i]]+=-LeftCoeff[i];
				flag = true; 
				}


		}

//CHAHGE RHS
	if(flag)
	{
		for( int j = 0; j < Rsize; j++)
		{
			XN[RightSp[j]]+=RightCoeff[j];
		
		}

	}
return flag;
}



//calculates propensity function
double 
Reaction::get_AM(const std::vector<double>& XN )
{
double propensity = Rate*calc_XN(XN,LeftSp,LeftCoeff);
return propensity;

}



void Reaction::add_k(double coeff)
{
Rate=coeff;
}





double Reaction::calc_XN(const std::vector<double>& XN,
						 const std::vector<int>& Sp,
						 const std::vector<int>& Coeff)
{
	
	//double xval[10]; //array for xval for propensity function
//int count_coeff[10]; 
	std::vector<double> xval; //array for xval for propensity function
	std::vector<int> count_coeff; //array for reaction coefficient
int size = Sp.size();     // size set if reaction first or second order
double vj = 1;

//loop to the size of species
	for(int i =0 ; i < size; i++)
	{
			
		xval.push_back(XN[Sp[i]]);
		count_coeff.push_back(Coeff[i]);
		
		
			if(Coeff[i]==0) xval[i]=1;
			
				int count = 1;
			//start at 1
			for(int j = 1; j < count_coeff[i]; j++)
			{
			count++;	
			//maths could be wrong here!!
			xval[i] = xval[i]*(xval[i] - 1)/static_cast<double>(count); 
						
			}

			//if (size == 1) 
			//	return (xval[0]);
			vj = xval[i]*vj;
	}

			return vj;	
		//return (xval[0])*(xval[1]);

}



void 
Reaction::parse(std::string reaction,
				const std::vector<std::string>& NAMES)
{
//delimiters
std::string delim=(" *+\t");

//left and right strings

std::string left;
std::string right;

// Skip delimiters at beginning.
	std::string::size_type lastPos = reaction.find_first_not_of(delim, 0);
// Find first "non-delimiter".
	std::string::size_type pos     = reaction.find("->");



//parse left and right side!!
left = reaction.substr(lastPos, pos - lastPos);
lastPos = reaction.find_first_not_of(delim, pos +2); 
right = reaction.substr(lastPos);

parseRxn(left, NAMES,LeftSp,LeftCoeff);
parseRxn(right, NAMES,RightSp,RightCoeff);


// add set coefficients!
add_set();
}



void
Reaction::parseRxn(std::string left,
				   const std::vector<std::string>& names,
				   std::vector<int>& Sp,
				   std::vector<int>& Coeff)
{

std::string delim=(" *+\t");

//define default count reaction
int buffer,i=0;	
std::string str;	
std::string str_coeff;
//iteration
typedef std::vector<std::string> pStr;
typedef pStr::iterator Iter;

//break the string up into smaller bits
std::vector<std::string> Parse;	
std::string::size_type lastPos;
std::string::size_type pos;

//location of the parsing string
lastPos = left.find_first_not_of(delim,0);
pos = left.find("+",lastPos);


	//define the left parse
		Parse.push_back(left.substr(lastPos,pos - lastPos));

	while(pos!=std::string::npos) 
		{
		
		//define the right parse
		lastPos = left.find_first_not_of(delim,pos);
		Parse.push_back(left.substr(lastPos,pos - lastPos));
		pos = left.find("+",lastPos);

		}



	for(Iter j = Parse.begin(); j!= Parse.end(); j++)
	{
		lastPos = j->find_first_not_of(delim,0);
		pos = j->find("*",lastPos);
// calculate the coefficients here!!
		if(pos!=std::string::npos)
		{
			
			//position of numeric character!!
			str_coeff = j->substr(lastPos,pos - lastPos);	
			lastPos = j->find_first_not_of(delim, pos);
			pos =  j->find_first_of(delim, lastPos);

			str = j->substr(lastPos, pos - lastPos);
			
			//stringstream class to read data
			std::istringstream si(str_coeff);
			si>>buffer;
			Coeff.push_back(buffer);

		}
		else
		{
			pos = j->find_first_of(delim, lastPos);
			str = j->substr(lastPos, pos - lastPos);
			 Coeff.push_back(1);
		}
	
		//code to determine the species type
		for(i=0;i<names.size();i++) 
			{
				buffer = i;
				if(names[i]==str) break;
			}
		
		Sp.push_back(buffer);
	}


}



void Reaction::add_set()
{
	for(std::vector<int>::iterator i = LeftSp.begin();
 i!=LeftSp.end(); i++)
 {
	 Left.insert((*i+1));
 }
//Left.print();
 
 //add right species
for(std::vector<int>::iterator j = RightSp.begin();
 j!=RightSp.end(); j++)
 {
		 Right.insert((*j+1)); 
 }

Union = Left + Right;

}






void Reaction::getAffects(sets<int>& affects)
{


affects = Union;
//affects.print();

 
}




void Reaction::getDepends(sets<int>& dep)
{
dep = Left;
//dep.print();
}
