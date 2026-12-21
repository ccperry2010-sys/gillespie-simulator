// DrData.h: interface for the DrData class.
//
//////////////////////////////////////////////////////////////////////

#ifndef DRDATA_H
#define DRDATA_H 

#include "Test5.h"
#include "Reaction.h"
//#include "Require.h"
//#include <vector>
#include <string>
//#include <iostream>
#include <fstream>
#include <assert.h>
//#include <deque>
//#include "cppbits.h"
#include "Tset.h"
//#include "Algol7.h"
	

class DrData : public data  
{
public:
	virtual void add_names(const std::string& name);
	virtual void names(std::ostream& os=std::cout) const; //display names
	virtual bool add_set(int aff, int dep);
	virtual void add_set(int val, std::vector<int>&coeff);
	//define exception class

	//virtual void Readfile();	
	DrData();
	DrData(int c_M, int c_N);
	//copy constructor and assignment operator
	DrData(const DrData& rhs);
	DrData& operator=(const DrData& rhs);	
	virtual ~DrData();
	void change_X(const int& value3); // change populations
	void add_AM();// create array of rxn combinations
	 void add_AM(const int& index); //overloaded
//should make this public
std::vector<Reaction*> React;
//STORES NAMES OF REACTION SPECIES
	
//PARSE NAMES OF SPECIES
virtual void add_step(double step_size);

protected:
std::vector<std::string> Names;
//read data file
//std::ifstream Infile;

int rxncount;

};



#endif
