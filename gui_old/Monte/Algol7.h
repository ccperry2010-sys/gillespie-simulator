// ALGOL.h: interface for the ALGOL class.
//
//////////////////////////////////////////////////////////////////////

#ifndef ALGOL_H
#define ALGOL_H
//random generator header file
#include "stdafx.h"
#include "T_rand.h"
#include "MMXRand.h"
//#include "progress.h"
//priority queue class
#include "PrtyQ6.h"
//#include "pnode.h"
//#include "PrtyQ7.h"
#include <ctime>
#include <cstdio>
#include <cstdlib>
#include <cmath>
//#include <vector>
#include<limits>
#include<float.h>
#include <fstream>
//include exception class


typedef std::vector<int> dIntmatrix;
typedef std::vector<dIntmatrix> Dmatrix;
//DEFINE INFINITY
const float INF = FLT_MAX;






//template functions





////////template classes
template <class T>
class ALGOL  {
protected:
//TRandom3 TRAND; // random number generator instance
MMXTwister TRAND;
//virtual double t_exp(double AM); //exponential function	

public:
	//declare global variable for counting 
//	constructors
	ALGOL() { }

		virtual void add_seed(int seed =0);
		virtual void run(T& ptr, std::ostream& fout, CDialog* m_ProgDlg);
		//	bool Create();
		void print(std::ostream& os) const;
		void Display(T& ptr,const double& p_out, std::ostream& os=std::cout) const;
	virtual ~ALGOL(){}
private:
	int Loop(double& A02, T& ptr); 
protected:
//	T ptr;
	//CProgressCtrl* pBar;
	//Cprogress* m_ProgDlg;
//	CView* m_pView;

};

//ALGOL<>::g_count =0;
//// member functions  /////////////////////////////////////////////
/*
template <class T>
bool ALGOL<T>::Create()
	{

		return CDialog::Create(IDD_DIALOGBAR);
        

	}

*/

template <class T>
inline void ALGOL<T>::add_seed(int seed)
{

 TRAND.MSeed(seed);


}


template <class T>
inline void ALGOL<T>::Display(T& ptr,const double& p_out, std::ostream& os=std::cout) const
{
	// format the output text
	
			ALGOL::print(os);
			//os.width(20);
			 os<<p_out<<"\t";
			 //os.width(20);
			 os<<ptr.get_temp()<<"\t"; //added
             
// print out the concentrations to the screen
		 {				//local scope variable i
		for(int i=0;i<ptr.get_number_of_sp();i++){
			  //os.width(20);
             
			os<<ptr.get_XN(i)<<"\t";
			}
		 }
		 os<<std::endl;
		
}
/*
template <class T>
inline double 
ALGOL<T>::t_exp(double AM) //exponential function
{



double rNum = 0;
 //     while ((rNum == 0) || (rNum == 1))
	  //rNum = 1-TRAND.Rndm();
	  rNum = 1-TRAND.rand();
   
	

		{

			return log(1/(rNum))/AM;
		}
	

} 

*/

template <class T>
inline int ALGOL<T>::Loop(double& A02, T& ptr)
{
	double sum = 0;
		int c_M = ptr.get_number_of_rxn(); 
				for (int i = 0;i < c_M; i++)
				{
					
					sum = ptr.get_A0(i);
					
					if (sum >= A02) 
					{
							ptr.set_count(i);
						return ptr.get_count();
							
					}
					// break from this loop
				}	
return c_M;				

}



template <class T>
void ALGOL<T>::run(T& ptr, std::ostream& fout,CDialog* m_ProgDlg)
	{
MSG message;

	//initializes rand number generator

     //MMXTwister TRAND;
	 //TRAND.MSeed(MTseed);


	 double t_out = 0;   //output variables
	 double  A0 = 0; 
	 double A02 = 0;
	 double t_in = 0 ,tmax = 0,t_inc = 0;
	 double t_rand = 0;
	 double x_rand = 0;
	 int  c_N = 0, c_M = 0;
	  //temperature variables
	  double T0 =0, T_var=0;
	  double hrate = ptr.get_hrate();
	  T0 = ptr.get_temp();


int StepIt = 0;
CProgressCtrl* pBar = (CProgressCtrl*)m_ProgDlg->GetDlgItem(IDC_PROGRESS2);

// random number generator instance
//	TRandom3 TRAND; 
	
	c_M =ptr.get_number_of_rxn();  
	c_N =ptr.get_number_of_sp();
		
// intialize the time variables
	tmax=ptr.get_t_max();
	t_inc=ptr.get_t_inc();
    //ptr->add_time(t_out);
while((t_out<=tmax)) 
	{
	//allow user to interupt calc
			if (::PeekMessage(&message,NULL,0,0,PM_REMOVE))
			{
			::TranslateMessage(&message);
			::DispatchMessage(&message);
			}
	//test conditions T<TMAX
		// calculate the propensity functions	
	//add time 
	
		ptr.add_AM();
		A0= ptr.get_A0(c_M);
// call the random number generators
//		TRAND.SetSeed(1233);
			 //t_rand=TRAND.Rndm();
			 //x_rand=TRAND.Rndm();
			 t_rand=TRAND.rand();
			 x_rand=TRAND.rand();
//variable t_in the initial time, with the correct distribution
			
			 t_in+=(double(1)/A0)*log(double(1)/t_rand);
		//check t_in has advanced beyond the printout time
			//ptr->add_time(t_out);
			 if (t_in>t_out) 
			{
			// formating fields
			
			// print out time increment
				//ALGOL::Display(ptr,t_out);
				ALGOL::Display(ptr,t_out, fout);
					
					t_out+=t_inc;
					//time line
					StepIt = static_cast<int>((t_out/tmax)*100);
					T_var = T0 + hrate*t_out;
				    ptr.add_temp(T_var);
				//t_out = t_in;
			pBar->SetPos(StepIt);

			} // inner time incr loop
	
			// this is were the real stuff is going on
                A02=x_rand*A0;
			int count = Loop(A02, ptr);
	        ptr.change_X(count);
	// break condition if reaction comes to completion
//if (!ptr.get_flag())	 
//break;

	}	
//clean up

}




template <class T>
inline void ALGOL<T>::print(std::ostream& os) const
{
	os.setf(std::ios::left,std::ios::adjustfield);
os.precision(4);
//os.width(20);
}


//***************************************************************//
// inheritance***************************************************//


template<class T>
class NextReaction:public ALGOL<T> {
protected: 

//time dependent variables
	double t_out;   //output variables
	double AM; 
	double t_in;
	double pr_old;
	double tmax;
	double t_inc;
	//double time;
	int Infinity;//BOOL OPERATION
	double rNum; //random number
	
	//TRandom3 TRAND;
//node TEMP;

public:
//	void Sim(T ptr, std::ostream& fout, int input=1, int count = 1);

	NextReaction(int c_M =4);	//constructor
	NextReaction(const NextReaction& rhs);
	NextReaction& operator=(const NextReaction& rhs);
	void calculateNewTime(int index,node& ); //non mu
	void updateTime (int index, node& );	 //mu
	
	//dependency graph data structure
	void Build(T& ptr ,Dmatrix& );//

	virtual ~NextReaction(){}//destructor
    virtual void GB_run(T& ptr, std::ostream& fout, CDialog* m_ProgDlg, bool value=true); 
	

};


template <class T>
NextReaction<T>::NextReaction(int c_M):AM(0),pr_old(0),t_in(0),
t_inc(0), t_out(0), tmax(0),Infinity(0), rNum(0)
{
	
	
}
//copy and assignment operators
template <class T>
NextReaction<T>::NextReaction(const NextReaction& rhs)

{
	AM=rhs.AM;
	pr_old = rhs.pr_old;
	t_in=rhs.t_in;
    t_inc = rhs.t_inc;
	t_out = rhs=t_out;
	tmax = rhs.tmax;
	Infinity = rhs.Infinity;
	TRAND = rhs.TRAND;

}

template <class T>
NextReaction<T>& 
NextReaction<T>::operator=(const NextReaction& rhs)
{
 
	if (this==&rhs) return *this;

	AM=rhs.AM;
	pr_old = rhs.pr_old;
	t_in=rhs.t_in;
    t_inc = rhs.t_inc;
	t_out = rhs=t_out;
	tmax = rhs.tmax;
	Infinity = rhs.Infinity;
	TRAND = rhs.TRAND;
return *this;
}



///graph data structures
template <class T>
inline void
NextReaction<T>::Build(T& ptr, Dmatrix& Gnode)
{
int j;
int count = ptr.get_number_of_rxn();

	
	for(j = 0; j < count; j++)
	{	
		
		
			//add_edge(j,ptr, Gnode);
		dIntmatrix  pInode;
		//add self edge
		pInode.push_back(j);
		ptr.add_set(j,pInode);
		// add edge
		Gnode.push_back(pInode);
	}
}



template <class T>
inline void
NextReaction<T>::calculateNewTime (int index,node& TEMP)
{

		double time,rNum;
       //while ((rNum == 0) || (rNum == 1))
	  //rNum = 1-TRAND.Rndm();

  if (AM == 0)
    {
      Infinity = 1;
      time = INF;
	 
	  
    }
  else 
    {
      Infinity = 0;
	  		rNum = 1.0-TRAND.rand();
			//rNum = 1.0-TRAND.Rndm();
      time = (double(1)/AM)*log(double(1)/rNum)+ t_in;
		  
		
	 
    }
//update time
	  TEMP.add_time(time);
	  TEMP.add_AM(AM);
	  TEMP.add_Infinity(Infinity);
	  
}




template <class T>
inline void
NextReaction<T>::updateTime (int index,node& TEMP)
{
	double time;

  if (AM == 0)
    {
     Infinity = 1; 
     time = INF;

   
    }
  else 
    {
	  Infinity = 0;
		
		
      time = (pr_old/AM) * (TEMP.get_time() - t_in) + t_in;
	  
    }
//update time
 
 
  TEMP.add_time(time);
  TEMP.add_AM(AM);
  TEMP.add_Infinity(Infinity);
  
}





template <class T>
inline void NextReaction<T>::GB_run(T& ptr, 
							         std::ostream& fout, CDialog* m_ProgDlg, bool value) 
{

MSG message;
//	if(ptr==NULL) throw MatrixEx(MTX_ALLOC);
//initialize 
//1. generate dependency graph
//2. generate priority queue
//3. let mu be reaction whose putative time 
//4. set time min time
//5. for each edge of dependency graph update ai;
//6	go to 3


	
//  define variables for the monte-carlo algorithm
	int c_M =ptr.get_number_of_rxn();  
	int c_N =ptr.get_number_of_sp();
	int j=0, mu = 0; // i is index and mu is the reaction to change
//initializes
	//TRAND.MSeed(MTseed);
	//TRAND.SetSeed(MTseed);
	 Infinity = 0;
	 AM = 0;
	 pr_old = 0;
	 t_out = 0.0;   //output variables
	 t_in = 0.0;
	 tmax = 0;
	 t_inc = 0.0;
	 Dmatrix Gnode;   //nodes
	 node TEMP;
	PrtyQ Rsp(c_M);	// make this part of the class

	


int StepIt = 0;
CProgressCtrl* pBar = (CProgressCtrl*)m_ProgDlg->GetDlgItem(IDC_PROGRESS2);


//temperature variables
	  double T0 =0, T_var=0;
	  double hrate = ptr.get_hrate();
	  T0 = ptr.get_temp();
//array of node vectors
	  std::vector<node> pNodeVector;
//iteration
typedef std::vector<int> pInt;
typedef pInt::iterator Iter;

//initialize dependency graph
		Build(ptr, Gnode);
//calculate propensity functions
		ptr.add_AM();

		//TRAND.SetSeed(170773);
// 1 insert into priority queue
	for (j = 0; j < c_M; j++)
	{
//get_propensity
	AM = ptr.get_AM(j);
	//insert temp object - REACTION INDEX
	TEMP.add_index(j);
	//GENERATE RANDOM NUMBER AND INSERT IT
		//TEMP.add_time(t_exp(AM));
		 calculateNewTime (j,TEMP);
		pNodeVector.push_back(TEMP);
		//Rsp.Insert(&TEMP);

	}
//build heap
	Rsp.Insert(pNodeVector);
	// intialize the time variables
	tmax = ptr.get_t_max();
	t_inc = ptr.get_t_inc();
      
	//seed rand number
		//TRAND.MSeed();
	while((t_out<=tmax)) 
	{
		//allow user to interupt calc
		if (::PeekMessage(&message,NULL,0,0,PM_REMOVE))
				{
				::TranslateMessage(&message);
				::DispatchMessage(&message);
				}
// 2 find the minimum value
		//TEMP = Rsp.pmin();
		mu = Rsp.pminIndex();
// 3 index of minimum value 
		//mu = TEMP.get_index();
		
		t_in =pNodeVector[mu].get_time(); 
		// add time here
	
		//std::cout<<mu<<std::endl;
// 4 change the number of molecules to reflect reaction
		ptr.change_X((mu+1));
	// break condition if reaction comes to completion
//if (!ptr.get_flag())	 
//break;
// 5  for each edge of dependency graph

	//get curent reaction

		//change node
			pr_old = ptr.get_AM(mu); //get current propensity
			//update propensity
			ptr.add_AM(mu);
			AM = ptr.get_AM(mu);

// generate new random number

		   calculateNewTime (mu,pNodeVector[mu]);
				Rsp.Update(mu,&pNodeVector[mu]);
//check t_in has advanced beyond the printout time
//write the names to out file
			//ptr->add_time(t_out);
			 
			if (t_in>t_out) 
			{
			
				// formating fields
			// print out time increment
				  //ALGOL<T>::Display(ptr,t_out);
			      ALGOL<T>::Display(ptr,t_out, fout);
				t_out+=t_inc;

				StepIt = static_cast<int>((t_out/tmax)*100);

				T_var = T0 + hrate*t_out;
				ptr.add_temp(T_var);
					pBar->SetPos(StepIt);

			} // inner time incr loop


//  5a update the propensity functions	

//not the root
	for(Iter i = Gnode[mu].begin()+1;i!=Gnode[mu].end();i++)
			{	
			//reaction index
		
			//get curent reaction
			pr_old = ptr.get_AM(*i);
		
			Infinity = (pr_old==0)?1:0;
			//update propensity
			ptr.add_AM(*i);
			AM = ptr.get_AM(*i);
				
					if (Infinity)
					{
							//rNum = TRAND.rand();
					       calculateNewTime (*i,pNodeVector[*i]);
						   //Rsp.Update(*i, &TEMP);
					}
						else
						{
							updateTime (*i,pNodeVector[*i]);
							

						
						}
						Rsp.Update(*i, &pNodeVector[*i]);
					
			}//end of for loop
	
		}//end of while loop

//clean up

}



////////////////////


#endif 
