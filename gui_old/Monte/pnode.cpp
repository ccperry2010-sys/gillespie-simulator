#include "stdafx.h"
#include "pnode.h"

bool node:: operator>(const node& a)
{

return (get_time() > a.get_time());
}


bool node:: operator<(const node& b)
{

return (get_time() < b.get_time());
}



node& node:: operator=(const node& rhs)
{
if (this==&rhs) return *this;

Index = rhs.Index;
AM = rhs.AM;
time = rhs.time;
	
return *this;
}



node::node(const node& rhs)
{



Index = rhs.Index;
AM = rhs.AM;
time = rhs.time;
}

void node::add_AM(double val)
{
AM = val;
//Infinity =(AM==0)?1:0;	//update propensity 

}


double node::get_AM() const
{

return AM;

}
