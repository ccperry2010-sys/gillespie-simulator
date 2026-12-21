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
#include<vector>
#include<iostream>

//include exception class



class node 
{
public:
	node():Index(0), time(0),AM(0), Infinity(0){}
//COPY CONSTRUCTOR AND ASSIGNMENT OPERATOR
node(const node&);
node& operator=(const node&);

//define operators
bool operator>(const node& a);
bool operator<(const node& b);
//reference


virtual ~node(){}
//add data to node
void add_index(int IDX)    {Index=IDX;}
void add_Infinity(int INF)    {Infinity=INF;}
void add_time (double TIME) { time=TIME;}
void add_AM(double val);//
double get_AM() const;
//accessors
int get_index()const {return Index;}
int get_Infinity()const {return Infinity;}
double get_time()const {
		
	return time;
}

protected:
int Index;
int Infinity;
double time;
double AM; // old and current propensity functions
};




class Table 
{
public:
	Table(const Table&);
Table& operator=(const Table&);

	Table():pos(0){}
virtual ~Table(){}
//add data to node
void add_position(int IDX)    {pos=IDX;}
//accessors
int get_position()const {return pos;}
protected:
int pos;
};



/////////////////////////
//use associative container to keep everything sorted

class PrtyQ  
{

public:

void Insert(const node* x);
void Insert(std::vector<node>& NodeVector);
//void Insert(const int index, const double time);
const node& pmin() const;//mimimum value
const int pminIndex() const;
int Num() const;//number of elements in heap
void Update(int index,const node* data ); //special update function
const node& GetNode(int i); //gets the index of reaction
const int GetNodeIndex(int i);//get index of reaction
void BuildHeap(); //builds the heap
//constructors
PrtyQ(int max =4);//DEFAULT CONSTRUCTOR
PrtyQ(const node* arr, int max);//DEFAULT CONSTRUCTOR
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
	std::vector<node> elms;  //constant defined in test5.h header file
	std::vector<Table> Gptr; //array of pointers reaction
int N; //counter of reactions
int Max; //max number of rxns
int doing_max_heap;

int Update_Aux(int index);
//int Update_Aux(int count);
//moving up and down in the heap
virtual void siftup(const int k);
virtual void siftdown(const int i);
//parent and children node index
virtual int Parent(int i);
virtual int ChildCheck(int i);


//comper higher and lower precedent
int Higher(const node* a, const node* b);
int Lower(const node* a, const node* b);
//swap function
void swap(node& x, node& y);
void swap(int& x, int& y);

};



#endif