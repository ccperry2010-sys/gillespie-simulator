#ifndef DATA_H
#define DATA_H
#include <iostream>
#include <vector>
//include exception class
#include "MatrixEx.h"
typedef std::vector<double> pIntmatrix;
typedef std::vector<double> pDmatrix;
//maximum number of reactions





	//Global variable
	const int MAX_SIZE =100;

class data 
{
protected:
	//array of reaction coefficients
	pDmatrix CM;
	pDmatrix AM;
	//array of M reaction combinations
	pIntmatrix XN;				// array of N reaction species 
	int number_of_rxn;		//number of reactions
	int number_of_sp;		// number of different reaction species
    int count_n;			//countering loop
    bool flag;				// true/false flag to terminate rxn
	double t_inc;			// time increment
	double t_max;			// max time
	double A0;              // total propensity function
	double t_time;			//current time
public: 
	virtual void add_no_species(int N);
	virtual void add_no_rxn(int M);
		// time intervals 1. tmax and tinc and current time
	virtual double get_t_inc();
	virtual void add_t_inc(const double& inc_index);
	virtual double get_t_max() const;
	virtual void add_t_max(const double& t_index);
	virtual double get_time() const;
	virtual void add_time(double time);
	//put default value here
	data();	// constructors
	data(int count_rxn,int count_sp);	// constructor 
	virtual ~data();		// destructor
	//copy constructor and assignment operator
	data(const data& rhs);
	data& operator=(const data& rhs);
	// AM member functions
    
	virtual void add_CM(const double& score_CM);//add the reaction coefficients
    virtual void add_AM();// create array of rxn combinations
	virtual void add_AM(const int& index);//function overload
	virtual void Int_AM(const double& propensity);//function overload
	virtual double get_AM(const int& index_AM);	
    virtual void  set_count(const int& counter);
    virtual int get_count() const;
    virtual bool get_flag() const; // returns true/false
	virtual void set_flag(bool b_Flag); // returns true/false
	//XN member functions
    virtual void getsum_XN(const double& value2, double* sum2);
	virtual void add_XN(const double& score_XN);
	virtual double get_XN(int& index_XN) const;
	virtual void change_X(const int& value3); // change populations
	virtual void print(std::ostream& os) const;//format display 
	
	// get reaction coefficients
	virtual int get_number_of_rxn() const;
	virtual int get_number_of_sp() const;

	//get A0
	 virtual double get_A0(const int& index);
	

};



#endif


