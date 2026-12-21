#ifndef MONTE_EX
#define MONTE_EX
#include "base.h"



class MatrixEx:public ExceptionBase
{
public:
	MatrixEx(MatrixError  err) {Error=err;}
	void Explain( std::ostream& fout=std::cout);
	~MatrixEx(){}

private:
	MatrixError Error;
};


#endif