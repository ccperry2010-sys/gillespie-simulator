// Reaction.h: interface for the Reaction class.
//
//////////////////////////////////////////////////////////////////////

#ifndef REACTION_H
#define REACTION_H

#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <deque>
#include <algorithm>
//#include "cppbits.h"
#include "Tset.h"

typedef std::vector<std::string> VString;
typedef std::vector<double> dIntMatrix;
class Reaction  
{
public:
	virtual void getDepends(sets<int>& dep);
	//overloaded
	//bool compare(dIntMatrix& affects);
	//virtual bool compare(sets& affects);
	//overloaded functions
	//void getAffects(dIntMatrix& affects);
	virtual void getAffects(sets<int>& affects);
	virtual void parse(std::string reaction,const std::vector<std::string>&);

	virtual void add_k(double coeff);
Reaction();

	virtual ~Reaction();
	
//changes the concentration
	bool change_X(std::vector<double>&);





//calculates propensity function
	double get_AM(const std::vector<double>& );

protected:
	void add_set();
double calc_XN(const std::vector<double>& XN,
						 const std::vector<int>& Sp,
						 const std::vector<int>& Coeff);
void parseRxn(std::string left, const std::vector<std::string>&,
			  std::vector<int>& Sp,std::vector<int>& Coeff);

	




//rate const
double Rate;
sets<int> Left; //set of left sp
sets<int> Right;//set of right sp
sets<int> Union;//set of excl union
std::vector<int> RightCoeff; //double
std::vector<int> LeftCoeff;
std::vector<int> RightSp;
std::vector<int> LeftSp;
//std::vector<std::string> names;

};



#endif 