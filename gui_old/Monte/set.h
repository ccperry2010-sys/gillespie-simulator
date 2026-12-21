/*----------------------------------------------------------------------------*
**  sets.h : class declaration for set operations using bit representations. 
**
**  Stephen R. Schmitt
*/

#ifndef SETS_H
#define SETS_H  
// MS Visual C++ file
#include "stdafx.h"
#include <iostream>
#include <vector>
#include <string>


class sets
{
public:
    //constructors
	sets(int n=4); //Number of elements position in set
	sets(std::vector<int>& elem); //Number of elements position in set
	~sets(){}; //destructor
    sets( const sets & );
		 
		 int  cardinality() const; //same as get elements
          int getNumElements () const;
          int getElement (int i) const;
          int find (const int& elem) const;
          int insert (const int & elem);
          void show()const;  
    const sets &operator = ( const sets & );
   
    sets operator + (const sets &rhs);//Union 2 sets
    sets operator * (const sets &rhs);//Intersection of 2 sets
    

private:
	std::vector<int> elements;  // the set
	int numElements;
};

#endif
