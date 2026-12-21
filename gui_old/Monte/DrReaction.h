// DrReaction.h: interface for the DrReaction class.
//
//////////////////////////////////////////////////////////////////////

#ifndef DRREACTION_H
#define DRREACTION_H

#include "Reaction.h"
#include <cmath> 



class DrReaction : public Reaction  
{
public:
	
	void add_varT(bool var);

	double get_temp() const;
	double get_mu() const;
	double get_energy() const;
	void add_temp(double temp);

	void add_energy(double E);
	void add_mu(double v);
	double get_AM(const std::vector<double>& X);
	
	DrReaction();
	virtual ~DrReaction();

protected:
	bool flag;
	double mu; //pre-exponential factor
	double Ea; //activation energy
	double T;  //current temp

};



#endif 
