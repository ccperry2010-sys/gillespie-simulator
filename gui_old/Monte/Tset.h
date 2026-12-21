#ifndef TSETS_H
#define TSETS_H  
#include "stdafx.h"
#include <iostream>
#include <vector>
#include <string>


template <class T>
class sets
{
public:
    //constructors
	sets(int n=4); //Number of elements position in set
	sets(std::vector<T>& elem); //Number of elements position in set
	~sets(){}; //destructor
    sets( const sets & );
		 
		 int  cardinality() const; //same as get elements
          int getNumElements () const;
          int getElement (int i) const;
          int find (const T& elem) const;
          int insert (const T & elem);
          void show()const;  
    const sets &operator = ( const sets & );
   
    sets operator + (const sets &rhs);//Union 2 sets
    sets operator * (const sets &rhs);//Intersection of 2 sets
    

private:
	std::vector<T> elements;  // the set
	int numElements;
};





template <class T>
sets<T>::sets(int n):numElements(0)
{
	elements.clear();
	//std::vector<int> temp (n);
	//elements= temp;
	// initialize to empty
}


template <class T>
sets<T>::sets(std::vector<T>& elem):numElements(elem.size())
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
template <class T>
sets<T>::sets( const sets &rhs )     // the set to copy
{
    elements.clear();
	numElements = rhs.numElements;
	//elements.resize(rhs.elements.size());             
    {
        for( unsigned i = 0; i < rhs.elements.size(); i++ )            // copy into new set
        elements.push_back(rhs.elements[i]);
	
    }
}

template <class T>
int sets<T>::find(const T& elem )const                           // index of the item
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
template <class T>
int sets<T>::insert( const T & elem )                        // index of the item
{
	// if the element is already in the set, return its index
  		int index = find (elem);
	  	if (index != -1) return index;
   // add the new elements and return its index
		/*
		if (numElements==elements.size())
		{
			elements.resize(elements.size()*2);
		}
		*/

		//BETTER TO PUT RESIZE HERE
		//index = numElements;
		elements.push_back(elem);
		//elements[index]=elem;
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
template <class T>
int sets<T>::getNumElements() const                        // index of the item
{
   return numElements;                // binary AND
}

template <class T>
int sets<T>::getElement(int i)const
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
template <class T>
void sets<T>::show()const                    // string of numbers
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
template <class T>
int sets<T>::cardinality() const                        // index of the item
{
   return numElements;                // binary AND
}
/*----------------------------------------------------------------------------*
**  "operator = " assigns the right hand side to this set.
**
**  returns: nothing
*/
template <class T>
const sets<T> &sets<T>::operator = ( const sets &rhs )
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
template <class T>
sets<T> sets<T>::operator + (const sets &rhs)
{
     
	 int SetSizeA = elements.size();
     int SetSizeB = rhs.elements.size();
	 //int NewSize = (SetSizeA+SetSizeB);
	 //std::cout<<SetSizeA<<SetSizeB<<std::endl;
    sets rv(*this);

    int x;
	//int y;
	//z = rv.numElements;
	//rv.elements.resize(NewSize);
//	Copy contents of rhs which are missing from setA to the union-set
     
	
				for (x=0; x < SetSizeB; x++)
				{
					
					if (rv.find(rhs.elements[x])==-1)
        			{
         			rv.elements.push_back(rhs.elements[x]);
						//rv.elements[z]= rhs.elements[x];
					rv.numElements++;
					//z++;
					}
				}
   		   
			 return rv;
}

/*----------------------------------------------------------------------------*
**  "operator * " performs set intersection operation (and).
**
**  returns: pointer to set
*/
template <class T>
sets<T> sets<T>::operator * (const sets &rhs)
{
    
     int x,y;
	 int SetSizeA = elements.size();
     int SetSizeB = rhs.elements.size();
	 //int NewSize = (SetSizeA+SetSizeB)/2;
	 //std::cout<<SetSizeA<<SetSizeB<<std::endl;
    //sets rv(*this);
	sets rv;
	//z=0;
//		rv.elements.resize(NewSize);
     for (x=0; x < SetSizeA; x++)
	     for (y=0; y < SetSizeB; y++)
     		{
            if (this->elements[x] == rhs.elements[y])
               {
         			rv.elements.push_back(this->elements[x]);
					//z++;	
					rv.numElements++;
               }
            }
         //rv.numElements = z;	
	 return rv;
}
#endif