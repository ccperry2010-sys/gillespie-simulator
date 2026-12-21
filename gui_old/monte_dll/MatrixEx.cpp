#include "stdafx.h"
#include "MatrixEx.h"


void MatrixEx::Explain(std::ostream& fout )
{

	//error messages
	switch(Error)
	{
	case MTX_ALLOC:
		AfxMessageBox("can't allocate memory\n");
		fout<<"can't allocate memory\n";
		break;
	case MTX_INCOMPAT:
			AfxMessageBox("operation w/ incompatible file type\n");
		fout<<"operation w/ incompatible file type\n ";
		break;
	case MTX_TIME:
			AfxMessageBox("maximum time-out-of-range\n ");
		fout<<"maximum time-out-of-range\n ";
			break;
	case MTX_STEP:
			AfxMessageBox("step size out-of-range\n");
		fout<<" step size out-of-range\n";
			break;
	case MTX_COUNT:
			AfxMessageBox("species number out-of-range\n");
		fout<<"species number out-of-range\n";
			break;
	case MTX_TEMP:
			AfxMessageBox("temperature  out-of-range\n");
		fout<<"temperature  out-of-range\n";
		break;
	case MTX_HRATE:
			AfxMessageBox("heating rate must be > 0");
		fout<<"heating rate must be > 0";
		break;
	case MTX_V:
			AfxMessageBox("pre-exponential factor must be  > 0\n");
		fout<<"pre-exponential factor must be  > 0\n";
		break;
	case MTX_EA:
			AfxMessageBox("Activation energy must be  > 0\n");
		fout<<"Activation energy must be  > 0\n";
		break;
	case MTX_ZERODIM:
			AfxMessageBox("reaction and species must be > 0\n");
		fout<<"reaction and species must be > 0\n";
		break;
	default:
			AfxMessageBox("unknown I/O exception\n");
		fout<<"unknown I/O exception\n";

	}

}