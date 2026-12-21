// @(#)root/base:$Name:  $:$Id: TRandom3.cxx,v 1.3 2000/11/22 08:35:44 brun Exp $
// Author: Peter Malzacher   31/08/99
// modified by Dr. Chris. Perry 31/07/01

//////////////////////////////////////////////////////////////////////////
//
// TRandom3
//
// Random number generator class based on
//   M. Matsumoto and T. Nishimura,
//   Mersenne Twistor: A 623-diminsionally equidistributed
//   uniform pseudorandom number generator
//   ACM Transactions on Modeling and Computer Simulation,
//   Vol. 8, No. 1, January 1998, pp 3--30.
//
// For more information see the Mersenne Twistor homepage
//   http://www.math.keio.ac.jp/~matumoto/emt.html
//
// Advantage: large period 2**19937-1
//            relativly fast
//              (only two times slower than TRandom, but
//               two times faster than TRandom2)
// Drawback:  a relative large internal state of 624 integers
//
//
// Aug.99 ROOT implementation based on CLHEP by P.Malzacher
//
// the original code contains the following copyright notice:
/* This library is free software; you can redistribute it and/or   */
/* modify it under the terms of the GNU Library General Public     */
/* License as published by the Free Software Foundation; either    */
/* version 2 of the License, or (at your option) any later         */
/* version.                                                        */
/* This library is distributed in the hope that it will be useful, */
/* but WITHOUT ANY WARRANTY; without even the implied warranty of  */
/* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.            */
/* See the GNU Library General Public License for more details.    */
/* You should have received a copy of the GNU Library General      */
/* Public License along with this library; if not, write to the    */
/* Free Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA   */
/* 02111-1307  USA                                                 */
/* Copyright (C) 1997 Makoto Matsumoto and Takuji Nishimura.       */
/* When you use this, send an email to: matumoto@math.keio.ac.jp   */
/* with an appropriate reference to your work.                     */
/////////////////////////////////////////////////////////////////////


#ifndef RAND_H

#define RAND_H
#include <iostream>
#include <cmath>
#include <ctime>




typedef int Int_t;
typedef unsigned long int UInt_t;
typedef double Double_t;

const UInt_t RSIZE=624;
const Double_t M_PI = 3.1415926535897932384626433832795;

class TRandom 
{

protected:
	UInt_t fMt[RSIZE];
	Int_t fCount624;
	UInt_t fSeed;
public:
	TRandom() { SetSeed(0); }
	virtual ~TRandom() { }
	void SetSeed(UInt_t seed1=0);


};



class TRandom3 :public TRandom 
{


public:
TRandom3(UInt_t seed2=0);

~TRandom3();
Double_t Rndm(Int_t=0);
void SetSeed(UInt_t seed3=0);

};



//// Normally distributed random number generator      //
/***************************************************************************
 * blitz/rand-normal.h    Random Gaussian (Normal) generator
 *
 * $Id: rand-normal.h,v 1.4 1998/03/14 00:04:47 tveldhui Exp $
 *
 * Copyright (C) 1997-1999 Todd Veldhuizen <tveldhui@oonumerics.org>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * Suggestions:          blitz-dev@oonumerics.org
 * Bugs:                 blitz-bugs@oonumerics.org
 *
 * For more information, please see the Blitz++ Home Page:
 *    http://oonumerics.org/blitz/
 *
 ***************************************************************************
 *
 * This generator transforms a (0,1] uniform distribution into
 * a Normal distribution.  Let u,v be (0,1] random variables. Then
 *
 *    x = sqrt(-2 ln v) cos(pi (2u-1))
 *
 * is N(0,1) distributed.
 *
 * Reference: Athanasios Papoulis, "Probability, random variables,
 * and stochastic processes," McGraw-Hill : Toronto, 1991.
 *
 ***************************************************************************
 */



class Normal:public TRandom3 
{

public:
    typedef double T_numtype;

    Normal(double mean = 0.0, double variance = 1.0)
        : mean_(mean), sigma_(sqrt(variance)) {}
    
  
   double Rndm();
    //inline functions
	void add_Gsigma(double sig) {sigma_=sig;}
	void add_Gmean(double av) {mean_=av;}

private:
    double mean_, sigma_;
    // constructor initializes the random number genrator
	TRandom3 uniform_;
};



#endif







