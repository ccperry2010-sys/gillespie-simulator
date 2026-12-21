//#include <iostream>
#ifndef NODE_H
#define NODE_H
//#include "stdafx.h"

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
	Table():pos(0){}
virtual ~Table(){}
//add data to node
void add_position(int IDX)    {pos=IDX;}
//accessors
int get_position()const {return pos;}
protected:
int pos;
};

#endif