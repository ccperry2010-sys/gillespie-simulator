#include "stdafx.h"
#include "PrtyQ6.h"


Table::Table(const Table& rhs)
{

pos=rhs.pos;
}


Table& 
Table::operator=(const Table& rhs)
{

	if (this==&rhs) return *this;
pos=rhs.pos;
return *this;


}



node::node(const node& rhs):Index(0), time(0),AM(0), Infinity(0)
{

AM=rhs.AM;
Index = rhs.Index;
Infinity=rhs.Infinity;
time=rhs.time;

}


node& 
node::operator=(const node& rhs)
{

if (this==&rhs) return *this;
AM=rhs.AM;
Index = rhs.Index;
Infinity=rhs.Infinity;
time=rhs.time;

return *this;


}




bool node:: operator>(const node& a)
{

return (this->get_time() > a.get_time());
}




bool node:: operator<(const node& b)
{

return (this->get_time() < b.get_time());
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




//constructors

PrtyQ::PrtyQ(int max):Max(max), N(0),
timeInfinity(0),doing_max_heap(0)
{
/*
	for (int i = 0 ; i < max; i++)
	{
		Gptr.push_back(new Table);
		elms.push_back(new node);
	}
*/

	//Gptr.reserve(max);
	//elms.reserve(max);
}


PrtyQ::PrtyQ(const node* arr, int max):Max(max), N(max),
timeInfinity(0),doing_max_heap(0)
{

	node temp;
	Table temp2;	
for (int i = 0 ; i < max; i++)
	{
		temp = arr[i];
		temp.add_index(i);
		temp2.add_position(i);
		Gptr.push_back(temp2);
		elms.push_back(temp);
	}
//build the heap
BuildHeap();

}





//destructor

PrtyQ::~PrtyQ()
{

	//clean up
/*
for (int i=0; i< Max;i++)
	{
		delete elms[i];
		delete Gptr[i];
	}
*/
}




PrtyQ::PrtyQ(const PrtyQ& rhs)
{



//int i;

N = rhs.N;
Max = rhs.Max;
 doing_max_heap = rhs.doing_max_heap;
 timeInfinity = rhs.timeInfinity;

 //empty vector
 Gptr.clear();
elms.clear();

	for(int i =0 ; i < rhs.N; i++)
	{

		Gptr.push_back(rhs.Gptr[i]);
		//Gptr[i]=rhs.Gptr[i];
		elms.push_back(rhs.elms[i]);
		//elms[i]=rhs.elms[i];
	}

 //Gptr =rhs.Gptr;
 //elms = rhs.elms;


}



PrtyQ&
PrtyQ::operator=(const PrtyQ& rhs)
{
	//int i;


if (this==&rhs) return *this;




N = rhs.N;
Max = rhs.Max;
doing_max_heap = rhs.doing_max_heap;
timeInfinity = rhs.timeInfinity;


	//empty vector
 Gptr.clear();
 elms.clear();
 
	for(int i =0 ; i < rhs.N; i++)
	{
		
		Gptr.push_back(rhs.Gptr[i]);
		//Gptr[i]=rhs.Gptr[i];
		elms.push_back(rhs.elms[i]);
		//Gptr.push_back(new Table);
		//Gptr[i]=rhs.Gptr[i];
		//elms.push_back(new node);
		//elms[i]=rhs.elms[i];
	}


 //Gptr =rhs.Gptr;
 //elms = rhs.elms;

return *this;
}



void
PrtyQ::Insert(const node* x)
{

N++;
int i = N - 1;
node temp;
Table temp2;

	if(N>Max) 
		Max = N;

		temp = *x;
		//add index
		temp2.add_position(i);
			Gptr.push_back(temp2);
		    elms.push_back(temp);

	    

// if time is infinity don't shift up
//inserts x into heap by grabbing next slot
	// bubbles up the tree until heap property is restored

siftup(i);
	

}

void
PrtyQ::Insert(std::vector<node>& NodeVector)
{

	Table temp;
	for(int i=0; i< NodeVector.size();i++)
	{
			
		N++;
		temp.add_position(i);//add POSITION IN QUEUE
		Gptr.push_back(temp);
		elms.push_back(NodeVector[i]);
		//keep heap property
		
		if(i!=0)
		{
			siftup(i);

		}
	

	}
//BuildHeap();
	

	if(N>Max) 
		Max = N;
//build beap


}



const node&
PrtyQ::pmin() const  //mimimum time
{

return elms[0];
}

const int PrtyQ::pminIndex() const
{

	return elms[0].get_index();

}

 void
 PrtyQ::add_Infinity(int inf)  //mimimum time
{

	timeInfinity = inf;
}



 int
 PrtyQ::get_Infinity() const //mimimum time
{

	return timeInfinity;
}



 void
 PrtyQ::BuildHeap()  //mimimum time
{

	
	for (int i = (N-1)/2; i>0; i--)
	{
		siftdown(i);

	}

}




 int
PrtyQ::Higher(const node* a, const node* b)
{
//return true if a has a higher prioroty than b.
//note: use a > b for a max heap and a < b for a min heap

//return doing_max_heap ? (a < b): (a > b);
	//return doing_max_heap ? (a > b): (a < b);
	return doing_max_heap ? (a->get_time() < b->get_time()): 
	(a->get_time() > b->get_time());
}






 int
PrtyQ::Lower(const node* a, const node* b)

{

//return true if a has a lower priority than b.
//note: use a < b for a max heap and a > b for a min heap

//return doing_max_heap ? (a > b): (a < b);
  //return doing_max_heap ? (a < b): (a > b);
  return doing_max_heap ? (a->get_time() > b->get_time()): 
	(a->get_time() < b->get_time());
}


 int
PrtyQ::Num() const
{

return N;

}




void 
PrtyQ::Update(int index, const node* data )
{

int count = Gptr[index].get_position(); //position in tree
//Given an index,Update exchanges 

elms[count] = *data;
Update_Aux(count);

}



int
PrtyQ::Update_Aux(int index)
{



timeInfinity = elms[index].get_Infinity();
//timeInfinity = data->get_Infinity();	
//if (p > 0) // not root
//out of range
//if(index < 0 || index > N) return 0;
if (index > 0 ) // not root

    {
      if (timeInfinity)
      	{
      	  siftdown(index);
      	  return 1;
      	}
	  int p = Parent(index);		//parent
		//if(Higher(&elms[index], &elms[p]))
		if(elms[index].get_time() < elms[p].get_time())
			{
				siftup(index);
			
			}
				else siftdown(index);
	}
  else
	siftdown(index);

return 0;



}



 void 
PrtyQ::siftup(const int k)
{

//code assumes that N>0 
int i = k;
int minus, plus,p;
// insert into tree
    p = Parent(i);
	if(  i!=0) 
	 //while(  i>0 )
	 {
		
		 if(elms[i].get_time() < elms[p].get_time())
		//swap index here 
		 {
			minus = elms[p].get_index();
			plus = elms[i].get_index();
			Gptr[minus].add_position(i);  
			Gptr[plus].add_position(p);	
		//swap data
			swap(elms[i],elms[p]);
			i = p;
		//decrease index
			siftup(i);
		 }
	
		 
	 }



}


 void 
PrtyQ::siftdown(const int i)
{


int c;

int minus, plus;
int count = i;
	
	//find min child
 //while (count < N)
 //{//while loop
	if ((2*count + 1 < N)&& (elms[2*count + 1] < elms[count]))
		c = 2*count + 1;
	else
		c = count;
	
	// choose min  child and min time

	if ((2*count + 2 < N)&& (elms[2*count + 2].get_time() < elms[c].get_time()))
		c = 2*count + 2;

    //if(elms[c].get_time() > elms[count].get_time()) break;
	//if(elms[c].get_time() < elms[count].get_time()) 
	if (c != count)	
		{
	//swap here
		minus = elms[count].get_index();
		plus = elms[c].get_index();
		Gptr[minus].add_position(c);
		Gptr[plus].add_position(count);
		swap(elms[count],elms[c]);
		//recurse to further adjust heap
		siftdown(c);
		}
		//count = c;
		
 //}//while loop	

}




const node& 
PrtyQ::GetNode(int i)
{
return elms[Gptr[i].get_position()];

}

const int 
PrtyQ::GetNodeIndex(int i)
{
return elms[Gptr[i].get_position()].get_index();

}

 int
PrtyQ::Parent(int i)
{

//	 if ((i%2) == 0)
//		 return (i-2)/2;
////	 else
//		 return (i-1)/2;

	//return((i - 1)>>1);
	//return((i + 1)/2);
	 return ((i + 1) / 2) - 1;
}


 
 int 
PrtyQ::ChildCheck(int i)
{

	 if ((2*i+2) <= (N-1))
		 return 2;
	 else if ((2*i+1)== (N-1))
		 return 1;
	 else
		 return 0;
}






 void 
PrtyQ::swap(node& x, node& y)
{

	node temp = x;
		x = y;
		y = temp;

}


void 
PrtyQ::swap(int& x, int& y)
{

	int temp = x;
		x = y;
		y = temp;

}


