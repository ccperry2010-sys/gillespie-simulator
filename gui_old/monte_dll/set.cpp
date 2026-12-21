/*----------------------------------------------------------------------------*
**  sets.cpp : class definitions for set operations using bit representations. 
**
**  Stephen R. Schmitt
*/
#include "stdafx.h"
//#include "cppbits.h"
//#include <iostream>                                 // MS Visual C++ file
#include "set.h"


/*----------------------------------------------------------------------------*
**  "sets()" default constructor, initializes elements of the set to zero.  
**
**  returns: nothing
*/
sets::sets(int n):numElements(0)
{
	//elements.clear();
	// initialize to empty
}


sets::sets(std::vector<int>& elem):numElements(elem.size())
{
//copy to vector
elements=elem;

}
/*----------------------------------------------------------------------------*
**  "sets()" copy constructor, initializes elements of the set to be
**  equal to the values of the argument set.  
**
**  returns: nothing
*/
sets::sets( const sets &rhs )     // the set to copy
{
    elements.clear();
	numElements = rhs.numElements;
	//elements.resize(rhs.elements.size());             
    {
        for( unsigned i = 0; i < rhs.elements.size(); i++ )            // copy into new set
        elements.push_back(rhs.elements[i]);
	
    }
}


int sets::find(const int& elem )const                           // index of the item
{
 for (int i=0; i<numElements; i++)
    		{
    	     if (elements[i] == elem) return i;
			}
	  	return -1;               // binary AND
}

/*----------------------------------------------------------------------------*
**  "insert()" puts an item into the set. Range errors are ignored.  
**
**  returns: nothing
*/
int sets::insert( const int & elem )                        // index of the item
{
	// if the element is already in the set, return its index
  		int index = find (elem);
	  	if (index != -1) return index;
   
		//BETTER TO PUT RESIZE HERE
		index = numElements;
		elements.push_back(elem);
		numElements++;
		return index;
                        
}

/*----------------------------------------------------------------------------*
**  "remove()" takes an item out of the set. Range errors are ignored.  
**
**  returns: nothing
*/

/*----------------------------------------------------------------------------*
**  "cardinality()" counts items in the set.
**
**  returns:  total items
*/
int sets::getNumElements() const                        // index of the item
{
   return numElements;                // binary AND
}


int sets::getElement(int i)const
{
              // all words in set
 if (i < numElements)
         {
            return elements[i];
         }
      else
         {
            //throw exception
			 return -1;
			 //cout << "Set index out of range." << endl;
            //exit (1);
         }      
}

/*----------------------------------------------------------------------------*
**  "define()" initializes elements of the set using an enumerated input 
**  string (numbers separated by spaces).  
**
**  NOTE: Values of set elements that are too large are ignored.
**
**  returns: nothing
*/
void sets::show()const                    // string of numbers
{
   int x;

	std::cout<<"{";
      if (numElements != 0)
         {
				for(x=0; x<numElements-1; x++)
               {
				   std::cout<<elements[x]<<", ";
               }
			   std::cout<<elements[x];   //Separate - to prevent a "," after last element
         }
		 std::cout<<"}\n";                           // advance
    
}

/*----------------------------------------------------------------------------*
**  "binary()" prints binary representation of set to stdout.
**
**  returns:  nothing
*/

/*----------------------------------------------------------------------------*
**  "cardinality()" counts items in the set.
**
**  returns:  total items
*/
int sets::cardinality() const                        // index of the item
{
   return numElements;                // binary AND
}
/*----------------------------------------------------------------------------*
**  "operator = " assigns the right hand side to this set.
**
**  returns: nothing
*/
const sets &sets::operator = ( const sets &rhs )
{
    elements.clear();
	numElements = rhs.numElements;
	//elements.resize(rhs.elements.size());
	
	
	if( &rhs != this )                              // avoid self assignment
    {
        for( unsigned i = 0; i < rhs.elements.size(); i++ )            // copy into new set
        elements.push_back(rhs.elements[i]);

		
    }

    return *this;                                   // enable x = y = z;
}

/*----------------------------------------------------------------------------*
**  "operator ~ " performs set complement operation (not).
**
**  returns: pointer to set
*/

		      
/*----------------------------------------------------------------------------*
**  "operator + " performs set union operation (or).
**
**  returns: pointer to set
*/
sets sets::operator + (const sets &rhs)
{
   int SetSizeA = elements.size();
     int SetSizeB = rhs.elements.size();
	 int NewSize = (SetSizeA+SetSizeB);
	 //std::cout<<SetSizeA<<SetSizeB<<std::endl;
    sets rv(*this);
    int x,z;
	z = rv.numElements;
	rv.elements.resize(NewSize);
//	Copy contents of rhs which are missing from setA to the union-set
     for (x=0; x < rhs.numElements; x++)
        if (rv.find(rhs.elements[x])==-1)
        	 {
         	rv.elements[z]= rhs.elements[x];
			rv.numElements++;
			z++;
             }
			   
			 return rv;  
	 
}

/*----------------------------------------------------------------------------*
**  "operator * " performs set intersection operation (and).
**
**  returns: pointer to set
*/
sets sets::operator * (const sets &rhs)
{
    int x,y;
	 int SetSizeA = elements.size();
     int SetSizeB = rhs.elements.size();
	 
	sets rv;

     for (x=0; x < SetSizeA; x++)
	     for (y=0; y < SetSizeB; y++)
     		{
            if (this->elements[x] == rhs.elements[y])
               {
         			rv.elements.push_back(this->elements[x]);
					
			
				rv.numElements++;
               }
         }
         
	 return rv;
     
}

/*----------------------------------------------------------------------------*
**  "operator - " performs set difference operation.
**
**  returns: pointer to set
*/

/*----------------------------------------------------------------------------*
**  "main()" program entry point, this test several set operation cases.
**
**  returns: 0 if no errors occur
*/
/*
int main( int argc, char* argv[] )
{
   
	int pA [] = {1,4,7,3,9,11 }; 
	int pB [] = { 6,8,9,1,9,3};
	std::vector<int> vA;
	std::vector<int> vB;

		for(int i=0; i< 6;i++)
		{
			vA.push_back(pA[i]);
			vB.push_back(pB[i]);
		}	
 sets A(vA), B(vB),C,D;
A.insert(21);
A.insert(11);
A.insert(31);
A.insert(13);
A.show();
C=A+B;
D=A*B;
C.show();
D.show();
std::cout<<C.cardinality();
//D.show();

B.show();

    return 0;
}

*/



/////////////////////////////////




