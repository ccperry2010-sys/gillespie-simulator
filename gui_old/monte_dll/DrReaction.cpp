// DrReaction.cpp: implementation of the DrReaction class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DrReaction.h"



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

DrReaction::DrReaction():Ea(30),mu(1), T(298),flag(false)
{
	
}

DrReaction::~DrReaction()
{
	
}


double DrReaction::get_AM(const std::vector<double>& X)
{

	double propensity;
	if(flag)
		propensity =mu*exp(-Ea/T) *calc_XN(X,LeftSp,LeftCoeff);
	else
		propensity =Rate *calc_XN(X,LeftSp,LeftCoeff);
	return propensity;
      
	
}

void DrReaction::add_mu(double v)
{
	mu = v;
}

void DrReaction::add_energy(double E)
{

	Ea = E;

}

/*
void DrReaction::add_beta(double b)
{
	beta = b;
}

double DrReaction::get_beta() const
{
	return beta;
}

 */

void DrReaction::add_temp(double temp)
{
	T = temp;
	
}



double DrReaction::get_energy() const
{
	return Ea;
}

double DrReaction::get_mu() const
{
	return mu;
}


double DrReaction::get_temp() const
{
	return (T);
}






void DrReaction::add_varT(bool var)
{

	flag = var;
}

