
//-------------------------------------
// MMXRand.cpp
//
//	written by Matthew Bellew (July 2000)
//		http://www.bellew.net/rand/MMXRand.html

//
// Derived from Richard Wagner's implementation
//		http://www-personal.engin.umich.edu/~wagnerr/MersenneTwister.html
// of MersenneTwister
//		http://www.math.keio.ac.jp/~matumoto/emt.html
//


//#ifndef _MMXRand_
#include "stdafx.h"
#include "MMXRand.h"
//#endif





void MMXTwister::MSeed(unsigned long seed)
	{
	

	if (seed == 0)
		{
//#ifdef _DEBUG
		seed = 4357U;
///#else
		seed = Hash(time(NULL) ^ clock());
//#endif
		}

	unsigned long *s;
	int i;
	for( i = N, s = m_state; i-- ; s++)
		{
		*s    = seed & 0xffff0000;
		*s |= ( (seed *= 69069U)++ & 0xffff0000 ) >> 16;
		(seed *= 69069U)++;
		}
	Reload();
	}



//
// Implementation of MersenneTwister using the MMX instruction
// by Matthew Bellew (July 2000)
//

void MMXTwister::MersenneTwister()
	{
/*	unsigned long *p = m_state;
	int i;
	for ( i = N - M; i--; )
		*p++ = twist(p[M], p[0], p[1]);
	for ( i = M; --i; )
		*p++ = twist( p[M-N], p[0], p[1] );

	*p = twist( p[M-N], p[0], m_state[0] );
*/


	static __int64 doubleZero = 0x0000000000000000;
	static __int64 doubleOne  = 0x0000000100000001;
	static __int64 doubleMagic= 0x9908b0df9908b0df;
	static __int64 doubleLow  = 0x7fffffff7fffffff;
_asm
	{
	mov edi, ecx
	mov	esi, ecx			// p = state

; for ( i = N - M; i--; )
;   *p++ = twist(p[M], p[0], p[1]);

	// NOTE
	// You can actually do three DWORDs at a time
	// by using the regular integer registers
	// However, it only helps performance about 10%
	// Careful coding of randInt() is more important
	// at that point.

	mov	ecx, 113
$LOOP1:
	movq	mm1, QWORD PTR [esi]
	movq	mm2, QWORD PTR [esi+4]
	movq	mm0, mm1
	pxor	mm0, mm2
	pand	mm2, [doubleOne]
	pand	mm0, [doubleLow]
	pxor	mm0, mm1
	pcmpeqd	mm2, [doubleOne]
	psrld	mm0, 1
	pand	mm2, [doubleMagic]
	pxor	mm0, mm2
	pxor	mm0, QWORD PTR [esi+(397*4)]
	add		esi, 8
	dec		ecx
	movq	QWORD PTR [esi-8], mm0
	jne SHORT $LOOP1

	// left over
	mov	ebx, DWORD PTR [esi]
	mov	edx, DWORD PTR [esi+4]
	mov	eax, ebx
	xor	eax, edx
	and	dl, 1
	and	eax, 7ffffffeH
	xor	eax, ebx
	shr	eax, 1
	neg	dl
	sbb	edx, edx
	and	edx, 9908b0dfH
	xor	eax, edx
	xor	eax, DWORD PTR [esi+(397*4)]
	mov	DWORD PTR [esi], eax
	add	esi, 4

; for( i = M; --i; )
;   *p++ = twist( p[M-N], p[0], p[1] );

	mov	ecx, 198
$LOOP2:
	movq	mm1, QWORD PTR [esi]
	movq	mm2, QWORD PTR [esi+4]
	movq	mm0, mm1
	pxor	mm0, mm2
	pand	mm2, [doubleOne]
	pand	mm0, [doubleLow]
	pxor	mm0, mm1
	pcmpeqd	mm2, [doubleOne]
	psrld	mm0, 1
	pand	mm2, [doubleMagic]
	pxor	mm0, mm2
	pxor	mm0, QWORD PTR [esi+(397-624)*4]
	add		esi, 8
	dec		ecx
	movq	QWORD PTR [esi-8], mm0
	jne SHORT $LOOP2

; *p = twist( p[M-N], p[0], state[0] );
	mov	ebx, DWORD PTR [esi]
	mov	edx, DWORD PTR [edi]
	mov	eax, ebx
	xor	eax, edx
	and	dl, 1
	and	eax, 7ffffffeH
	xor	eax, ebx
	shr	eax, 1
	neg	dl
	sbb	edx, edx
	and	edx, 9908b0dfH
	xor	eax, edx
	xor	eax, DWORD PTR [esi+(397-624)*4]
	mov	DWORD PTR [esi], eax

	emms
	}
	}




/*
//---------------------------------
// main.cpp
//


#include "windows.h"
#include "stdlib.h"
#include "stdio.h"


double elapsed()
	{
	static double last = 0.0;

	SYSTEMTIME syst;
	GetSystemTime(&syst);
	double now = syst.wHour * 60 * 60 + syst.wMinute * 60 + syst.wSecond + syst.wMilliseconds/1000.0;
	double e = now-last;
	last = now;
	return e;
	}



void main()
	{
	MMXTwister rand;

	elapsed();
    for (long i=0; i<60; i++)
		{
		for (long j=0 ; j<1000*1000 ; j++)
			{
			DWORD x = rand();
			// printf("%08x\n",x);
			}
		}
	printf("randomMT %3.4lf\n", elapsed());
	}
*/
