#include "stdafx.h"
#include "PrtyQ6.h"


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

	//elms.reserve(max);
	//Gptr.reserve(max);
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
		elms.push_back(temp);

		temp2.add_position(i);
		Gptr.push_back(temp2);

	}
//build the heap
BuildHeap();

}





//destructor

PrtyQ::~PrtyQ()
{



}




PrtyQ::PrtyQ(const PrtyQ& rhs)
{



int i;

N = rhs.N;
Max = rhs.Max;
 doing_max_heap = rhs.doing_max_heap;
 timeInfinity = rhs.timeInfinity;

 //empty vector
 Gptr.clear();
 elms.clear();
	for(i =0 ; i < rhs.N; i++)
	{
	Gptr.push_back(rhs.Gptr[i]);
	elms.push_back(rhs.elms[i]);
	}



}



PrtyQ&
PrtyQ::operator=(const PrtyQ& rhs)
{
	int i;


if (this==&rhs) return *this;




N = rhs.N;
Max = rhs.Max;
doing_max_heap = rhs.doing_max_heap;
timeInfinity = rhs.timeInfinity;


	//empty vector
 Gptr.clear();
 elms.clear();
	for(i =0 ; i < rhs.N; i++)
	{
	Gptr.push_back(rhs.Gptr[i]);
	elms.push_back(rhs.elms[i]);
	}



return *this;
}



void
PrtyQ::Insert(const node& x)
{

N++;
if(N>Max) Max = N;
int i = N - 1;
node temp;
Table temp2;

	    temp = x;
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




node
 PrtyQ::pmin() const  //mimimum time
{

return elms[0];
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

	
	for (int i = (N- 1)/2; i>=0; i--)
	{
		siftdown(i);

	}

}




 int
PrtyQ::Higher(const node& a, const node& b)
{
//return true if a has a higher prioroty than b.
//note: use a > b for a max heap and a < b for a min heap

//return doing_max_heap ? (a < b): (a > b);
	//return doing_max_heap ? (a > b): (a < b);
	return doing_max_heap ? (a.get_time() < b.get_time()): 
	(a.get_time() > b.get_time());
}






 int
PrtyQ::Lower(const node& a, const node& b)

{

//return true if a has a lower priority than b.
//note: use a < b for a max heap and a > b for a min heap

//return doing_max_heap ? (a > b): (a < b);
  //return doing_max_heap ? (a < b): (a > b);
  return doing_max_heap ? (a.get_time() > b.get_time()): 
	(a.get_time() < b.get_time());
}


 int
PrtyQ::Num() const
{

return N;

}




void 
PrtyQ::Update(int index, const node& data )
{

int count = Gptr[index].get_position(); //position in tree
//Given an index,Update exchanges 

elms[count] = data;
Update_Aux(count);

}



int
PrtyQ::Update_Aux(int index)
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
		if(Higher(elms[index], elms[p]))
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



 void 
PrtyQ::siftup(const int k)
{

//code assumes that N>0 
int i = k;
int minus, plus;
// insert into tree
/*
	while(  i>0 )
	 //while( ( i > 0) && !(timeInfinity))
	 {
		
		
		 if(elms[i].get_time() >= elms[Parent(i)].get_time()) break;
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

*/

 if (i!=0)
	{
	int parent = Parent(i);
	if(elms[i].get_time() < elms[parent].get_time())
		//swap index here 
		 {
			minus = elms[parent].get_index();
			plus = elms[i].get_index();
			Gptr[minus].add_position(i);  
			Gptr[plus].add_position(parent);	
		//swap data
			swap(elms[i],elms[parent]);
			i = parent;
			siftup(i);
		//decrease index
		 }

	}

}


 void 
PrtyQ::siftdown(const int i)
{
	
	 
//	 int c;

int minus, plus;
/*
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
	

	*/
	 int node = i;
	 int children = ChildCheck(node);
	 switch(children)

	 {
	 case 2:
		 //check if lt. child ir < rt
			if ((elms[2*node +1] < elms[2*node +2]))
			{
				if ((elms[2*node +1] < elms[node]))
				{

					minus = elms[node].get_index();
					plus = elms[2*node+1].get_index();

					Gptr[minus].add_position(2*node+1);
					Gptr[plus].add_position(node);

					swap(elms[node],elms[2*node+1]);
					//do again
					node = 2*node+1;
					siftdown(node);

				}
		


			}

			else  //rc < lc
			{
				if ((elms[2*node +2] < elms[node]))
				{

					minus = elms[node].get_index();
					plus = elms[2*node+2].get_index();

					Gptr[minus].add_position(2*node+2);
					Gptr[plus].add_position(node);

					swap(elms[node],elms[2*node+2]);
					//do again
					node = 2*node+2;
					siftdown(node);

				}


			}
			break;
	 case 1:
			if ((elms[2*node +1] < elms[node]))
				{

					minus = elms[node].get_index();
					plus = elms[2*node+1].get_index();

					Gptr[minus].add_position(2*node+1);
					Gptr[plus].add_position(node);

					swap(elms[node],elms[2*node+1]);
					//do again
					node = 2*node+1;
					siftdown(node);

				}
			break;
	 case 0:
		 break;
			



	 }// end of switch command
}




 node 
PrtyQ::GetNode(int i)
{
return elms[Gptr[i].get_position()];

}

 int
PrtyQ::Parent(int i)
{

	 if ((i%2) == 0)
		 return (i-2)/2;
	 else
		 return (i-1)/2;

	//return((i - 1)>>1);
	//return((i + 1)/2);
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


