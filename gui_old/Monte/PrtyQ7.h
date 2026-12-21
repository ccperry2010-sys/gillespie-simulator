/*
Priority queue class implementation based upon the 
following references:

1. "C++ Templates and Tools" by Scott Robert Ladd
M& T books (New York, 1995) p.140-151

2. "Clasical Algorithms in C++" by Nicolas Wilt
John Wiley (New York, 1995) p. p.60 - 73

3. "Efficient Exact Stochastic Simulation of Chemical
Systems with Many Species and Many Channels"
Michael A. Gibson and Jehoshua Bruck,
J. Phys. Chem. A 104 (2000) 1876 - 1889
*/

//#include <iostream>
#ifndef PRTYQ_H
#define PRTYQ_H
//#include "stdafx.h"
#include<vector>
#include<iostream>
//include exception class





/////////////////////////
//use associative container to keep everything sorted
template <class T>
class PrtyQ  
{

public:
void Insert(T* x);
//void Insert(const int index, const double time);
T pmin() const;//mimimum value
int Num() const;//number of elements in heap
void Update(int index,const T* data ); //special update function
T GetNode(int i); //gets the index of reaction
void BuildHeap(); //builds the heap
//constructors
PrtyQ(int max =4);//DEFAULT CONSTRUCTOR
PrtyQ(const T* arr, int max);//DEFAULT CONSTRUCTOR
//time inifinity
void add_Infinity(int inf);
int get_Infinity() const;
//time 

//COPY AND ASSIGNMENT CONSTRUCTORS
PrtyQ(const PrtyQ&);
PrtyQ& operator=(const PrtyQ&);
virtual ~PrtyQ();
int timeInfinity; //public access for infinity time
protected:
	std::vector<T> elms;  //constant defined in test5.h header file
	std::vector<Table> Gptr; //array of pointers reaction
int N; //counter of reactions
int Max; //max number of rxns
int doing_max_heap;

int Update_Aux(int index, const T* data);
//int Update_Aux(int count);
//moving up and down in the heap
virtual void siftup(const int k);
virtual void siftdown(const int i);
//parent and children node index
virtual int Parent(int i);
virtual int Lchild(int i);
virtual int Rchild(int i);

//compre higher and lower precedent
int Higher(const T* a, const T* b);
int Lower(const T* a, const T* b);
//swap function
void swap(T& x, T& y);
void swap(int& x, int& y);

};



//constructors
template <class T>
inline PrtyQ<T>::PrtyQ(int max):Max(max), N(0),
timeInfinity(0)
{

	
}

template <class T>
inline PrtyQ<T>::PrtyQ(const T* arr, int max):Max(max), N(max),
timeInfinity(0)
{

	T temp;
	Table temp2;	
for (int i = 0 ; i < max; i++)
	{
		temp = arr[i];
		temp.add_index(i);
		elms.push_back(temp);

		temp2.add_position(i);
		Gptr.push_back(temp2);

}
//build the heap
BuildHeap();

}





//destructor
template <class T>
PrtyQ<T>::~PrtyQ()
{



}




template <class T>
PrtyQ<T>::PrtyQ(const PrtyQ& rhs)
{





N = rhs.N;
Max = rhs.Max;
 doing_max_heap = rhs.doing_max_heap;
 timeInfinity = rhs.timeInfinity;

	for(i =0 ; i < rhs.Max; i++)
	{
	Gptr[i] = rhs.Gptr[i];
	elms[i] = rhs.elms[i];
	}



}


template <class T>
PrtyQ<T>&
PrtyQ<T>::operator=(const PrtyQ& rhs)
{
	int i;


if (this==&rhs) return *this;




N = rhs.N;
Max = rhs.Max;
doing_max_heap = rhs.doing_max_heap;
timeInfinity = rhs.timeInfinity;


	for(i =0 ; i < rhs.Max; i++)
	{
	Gptr[i] = rhs.Gptr[i];
	elms[i] = rhs.elms[i];
	}



return *this;
}



template <class T>
inline void
PrtyQ<T>::Insert(T* x)
{

N++;
int i = N - 1;
T temp;
Table temp2;

	    temp = *x;
		//add index
		temp2.add_position(i);
		elms.push_back(temp);
		Gptr.push_back(temp2);
		
// if time is infinity don't shift up
//inserts x into heap by grabbing next slot
	// bubbles up the tree until heap property is restored
if(i!=0)
siftup(i);
	

}



template <class T>
inline T
 PrtyQ<T>::pmin() const  //mimimum time
{

return elms[0];
}


template <class T>
inline void
 PrtyQ<T>::add_Infinity(int inf)  //mimimum time
{

	timeInfinity = inf;
}



template <class T>
inline int
 PrtyQ<T>::get_Infinity() const //mimimum time
{

	return timeInfinity;
}





template <class T>
inline void
 PrtyQ<T>::BuildHeap()  //mimimum time
{
T temp; //default contructor called
	
	for (int i = (N- 1)/2; i>=0; i--)
	{
		siftdown(i);

	}

}




template <class T>
inline int
PrtyQ<T>::Higher(const T* a, const T* b)
{
//return true if a has a higher prioroty than b.
//note: use a > b for a max heap and a < b for a min heap

return doing_max_heap ? (a < b): (a > b);
	//return doing_max_heap ? (a > b): (a < b);
	//return doing_max_heap ? (a->get_time() < b->get_time()): 
	//(a->get_time() > b->get_time());
}







template <class T>
inline int
PrtyQ<T>::Lower(const T* a, const T* b)

{

//return true if a has a lower priority than b.
//note: use a < b for a max heap and a > b for a min heap

 return doing_max_heap ? (a > b): (a < b);
  //return doing_max_heap ? (a < b): (a > b);
  //return doing_max_heap ? (a->get_time() > b->get_time()): 
	//(a->get_time() < b->get_time());
}

template <class T>
inline int
PrtyQ<T>::Num() const
{

return N;

}




template <class T>
inline void 
PrtyQ<T>::Update(int index, const T* data )
{

int count = Gptr[index].get_position(); //position in tree
//Given an index,Update exchanges 

elms[count] =*data;
Update_Aux(count, data);

}





template <class T>
inline int
PrtyQ<T>::Update_Aux(int index, const T* data)
{



	//return if out of range
		if(index < 0 || index > N) return 0;

//timeInfinity = elms[index].get_Infinity();
//timeInfinity = data->get_Infinity();	
//if (p > 0) // not root
if (index != 0 ) // not root

    {
      if (timeInfinity)
      	{
      	  siftdown(index);
      	  return 1;
      	}
	  int p = Parent(index);		//parent
		if(Higher(data, &elms[p]))
			{
				siftup(index);
			
			}
		//else if(Lower(data, &elms[p]))
				else 
			siftdown(index);
	
		
	}
  else
	siftdown(index);

return 1;



}



template <class T>
inline void 
PrtyQ<T>::siftup(const int k)
{

//code assumes that N>0 
int i = k;
int minus, plus;
// insert into tree

	while(  i>0 )
	 //while( ( i > 0) && !(timeInfinity))
	 {
		
		
		 if(elms[i].get_time() > elms[Parent(i)].get_time()) break;
		 if(elms[i].get_time() < elms[Parent(i)].get_time())
		//swap index here 
		 {
			minus = elms[Parent(i)].get_index();
			plus = elms[i].get_index();
			Gptr[minus].add_position(i);  
			Gptr[plus].add_position(Parent(i));	
		//swap data
			swap(elms[i],elms[Parent(i)]);
		//decrease index
		 }
		 //else
		//	 break;
	
		 i = Parent(i);
	 }



}


template <class T>
inline void 
PrtyQ<T>::siftdown(const int i)
{
	int c;

int minus, plus;
int count = i;
	while((  c = 2*count + 1) < N)
	{
	//find min child

	if ((c + 1 < N) && (elms[c+1] < elms[c]))
	{

//	if ((c + 1 < N) && (elms[c+1].get_time() < elms[c].get_time()))
		c+=1;
	
	}
	
	//compare current pos with min child
//	if(elms[count] < elms[c])
//	if (Higher(&elms[c], &elms[count])) break;
	if(elms[c].get_time() >= elms[count].get_time()) break;
	if(elms[c].get_time() < elms[count].get_time()) 
		{
	 
	//swap here
		minus = elms[count].get_index();
		plus = elms[c].get_index();

		Gptr[minus].add_position(c);
		Gptr[plus].add_position(count);

		swap(elms[count],elms[c]);
		
		}
	//else
	//	break;
		count = c;
	}
	

	
}




template <class T>
inline T 
PrtyQ<T>::GetNode(int i)
{
return elms[Gptr[i].get_position()];

}


template <class T>
inline int
PrtyQ<T>::Parent(int i)
{
	return((i - 1)>>1);
	//return((i + 1)/2);
}

template <class T>
inline int 
PrtyQ<T>::Lchild(int i)
{
	return((i + 1)*2) - 1;
	//return (2*i);
}


template <class T>
inline int 
PrtyQ<T>::Rchild(int i)
{
	return((i + 1)*2);
	//return (2*i + 1);

}


template <class T>
inline void 
PrtyQ<T>::swap(T& x, T& y)
{

	T temp = x;
		x = y;
		y = temp;

}

template <class T>
inline void 
PrtyQ<T>::swap(int& x, int& y)
{

	int temp = x;
		x = y;
		y = temp;

}



#endif