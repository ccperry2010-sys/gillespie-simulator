#include "stdafx.h"
#include "T_rand.h"

//______________________________________________________________________________
 TRandom3::TRandom3(UInt_t seed2)
{
//*-*-*-*-*-*-*-*-*-*-*default constructor*-*-*-*-*-*-*-*-*-*-*-*-*-*-*
//*-*                  ===================

   SetSeed(seed2);
}

//______________________________________________________________________________
 TRandom3::~TRandom3()
{
//*-*-*-*-*-*-*-*-*-*-*default destructor*-*-*-*-*-*-*-*-*-*-*-*-*-*-*
//*-*                  ==================

}

//______________________________________________________________________________
 Double_t TRandom3::Rndm(Int_t)
{
//  Machine independent random number generator.
//  Produces uniformly-distributed floating points between 0 and 1.
//  Method: Mersenne Twistor


    UInt_t y;

    const Int_t  kM = 397;
    const Int_t  kN = 624;
    const UInt_t kTemperingMaskB =  0x9d2c5680;
    const UInt_t kTemperingMaskC =  0xefc60000;
    const UInt_t kUpperMask =       0x80000000;
    const UInt_t kLowerMask =       0x7fffffff;
    const UInt_t kMatrixA =         0x9908b0df;

    //const UInt_t kMAG01[2] = {0x0,kMatrixA};

    if (fCount624 >= kN) {
      register Int_t i;

      for (i=0; i < kN-kM; i++) {
        y = (fMt[i] & kUpperMask) | (fMt[i+1] & kLowerMask);
        fMt[i] = fMt[i+kM] ^ (y >> 1) ^ ((y & 0x1) ? kMatrixA : 0x0);
      //fMt[i] = fMt[i+kM] ^ (y >> 1) ^ kMAG01[y&0x1];
      }

      for (   ; i < kN-1    ; i++) {
        y = (fMt[i] & kUpperMask) | (fMt[i+1] & kLowerMask);
        fMt[i] = fMt[i+kM-kN] ^ (y >> 1) ^ ((y & 0x1) ? kMatrixA : 0x0);
      //fMt[i] = fMt[i+kM-kN] ^ (y >> 1) ^ kMAG01[y&0x1];
      }

      y = (fMt[kN-1] & kUpperMask) | (fMt[0] & kLowerMask);
      fMt[kN-1] = fMt[kM-1] ^ (y >> 1) ^ ((y & 0x1) ? kMatrixA : 0x0);
    //fMt[kN-1] = fMt[kM-1] ^ (y >> 1) ^ kMAG01[y & 0x1];
      fCount624 = 0;
    }

    y = fMt[fCount624++];
    y ^=  (y >> 11);
    y ^= ((y << 7 ) & kTemperingMaskB );
    y ^= ((y << 15) & kTemperingMaskC );
    y ^=  (y >> 18);

    return ( (Double_t) y * 2.3283064365386963e-10); // * Power(2,-32)
}

//______________________________________________________________________________
 void TRandom3::SetSeed(UInt_t seed3)
{
//  Set the random generator sequence

   TRandom::SetSeed(seed3);
   fCount624 = 624;
   fMt[0] = fSeed;
   Int_t i;
   for(i=1; i<624; i++) {
     fMt[i] = (69069 * fMt[i-1]) & 0xffffffff;
   }
}



//______________________________________________________________________________
 void TRandom::SetSeed(UInt_t seed1)
{
//  Set the random generator seed
//  if seed is zero, the seed is set to the current  machine clock
//  Note that the machine clock is returned with a precision of 1 second.
//  If one calls SetSeed(0) within a loop and the loop time is less than 1s, 
//  all generated numbers will be identical!
   
  if( seed1==0 ) {
    time_t curtime;      // Set 'random' seed number  if seed=0
    time(&curtime);      // Get current time in fSeed.
    fSeed = (UInt_t)curtime;
  } else {
    fSeed = seed1;
	//ENCREMENT IN LOOP
  }
}

//________



// normal distribution implimentation

 double Normal::Rndm()
 { 
        double u, v;

        do {
            u = uniform_.Rndm();
            v = uniform_.Rndm();    
        } while (v == 0);

        return mean_ + sigma_ *sqrt(-2*log(v)) *cos(M_PI * (2*u - 1));
    } 





