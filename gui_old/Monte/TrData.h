// TrData.h: interface for the TrData class.
//
//////////////////////////////////////////////////////////////////////

#ifndef TRDATA_H
#define TRDATA_H
//#include "stdafx.h"
#include "DrData.h"
#include "DrReaction.h" 
//#include "Algol7.h"
//#include "PrtyQ6.h"
class TrData : public DrData  
{
public:
	virtual void ReSet();
	//void SimRun(std::ofstream& fout);
	void parse(std::string buff, int count);
	void add_time(double time); 
	virtual double get_hrate();
	virtual void add_temp(double temp);
	virtual void add_hrate(double beta);
	virtual double get_temp();
	//virtual void Readfile(const std::string& filename);
	TrData(int c_m, int c_n);
	TrData();
	//copy constructor and assignment operator
	TrData(const TrData& rhs);
	TrData& operator=(const TrData& rhs);
	virtual ~TrData();
	void add_AM();// create array of rxn combinations
	void add_AM(const int& index); //overloaded
	void change_X(const long int& value3); // change populations
	void add_set(int val, std::vector<int>&coeff); //d. graph									
	//CHANGE SET
//give this public access
	std::vector<DrReaction*> TReact;
//	NextReaction<TrData> NxtRxn;
	void tflag(bool flag);
protected:
	
	bool Tflag;
	double hrate;
	double t_temp;
    
	
};


#endif 
