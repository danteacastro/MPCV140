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

   A simple example on the use of the 'static' storage class modifier
   with local variables
*/

#include <16C65.H>

#define DUMMY_VALUE  -1

void ReadPortOnce()
{
  static long portvalue = DUMMY_VALUE;

  if (portvalue==DUMMY_VALUE)  // First call of function..
  {                            // ..value not read from PORTB
    portvalue = (unsigned char) PORTB;
  }
  else
  {
    // Executed 2nd, 3rd,..etc. times the function is called
  }
}

void main()
{
 ReadPortOnce();   // value read from PORTB
 ReadPortOnce();   // value not read
}
