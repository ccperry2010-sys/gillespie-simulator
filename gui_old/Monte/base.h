#ifndef EXCEPT_BASE
#define EXCEPT_BASE
#include <iostream>

enum MatrixError
{
MTX_ALLOC=0,
MTX_INCOMPAT,
MTX_TIME,
MTX_STEP,
MTX_COUNT,
MTX_TEMP,
MTX_HRATE,
MTX_V,
MTX_EA,
MTX_ZERODIM
};


class ExceptionBase
{
public:
	ExceptionBase() {}
	virtual ~ExceptionBase() {}
	virtual void Explain(std::ostream& out)=0;
};



#endif