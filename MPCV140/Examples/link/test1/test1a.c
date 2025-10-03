#pragma option v;
/*
   These routines may be adapted for any purpose when
   used with the MPC Code Development system.  No
   warranty is implied or given as to their usability
   for any purpose.

        (c) Copyright 1995,1996

        Byte Craft Limited
        Waterloo, Ontario
        Canada N2J 4E4
        (519) 888-6911

        Sherif Abdel-Kader

  This example is part of the linker project TEST1 and should
  only be compiled by running TEST.BAT
*/

#include <16c74.h>
#include <delay14.h>

#define LINKER
#include <math.h>

unsigned int a, sum;

static int bogus;

unsigned long l1,l2, l3;

extern unsigned int b;

extern unsigned int getsum();  // defined in TEST1B
void ClearWdt();   // defined here in TEST1A


void main()
{
  FSR = _q;  // testing access of a math library variable
  TRISB = 0xff;
  bogus = 5;
  sum = getsum();
  Delay_Ms_16MHz(5);
  bogus = a*b;
  l3 = l2*l1;
}

void ClearWdt()
{
 CLRWDT();
}
