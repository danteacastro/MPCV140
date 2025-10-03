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
*/

// This program illustrates the use of pointers to functions;
//
// NOTES:  1. Pointers to functions don't work with PIC16C5X
//         2. Pointers to functions don't work with forward
//            references (i.e. function must be defined before
//                        it is called through a pointer).
//         3. Parameter passing is not supported.
//
//         4. Calling function through pointer arrays is a two-step
//            process. First use a file pointer to read the address
//            from the array, then call the function through the pointer.
//

            
#include <16C74.h>

void f1(void)
{
   int y;
   y = 8;
   y++;
}

void f2(void)
{
 char c;
 c = PORTB+1;
 PORTA = c;
}


void f3(void)
{
 long l;
 l = 0x1122;
}


void (*fp) ();       // Pointer to function with no parameters

long fparr[] = {f1,f2,f3};

void main()
{
  unsigned int i;

  fp = &f1;    // Point to the function
  (*fp)();     // Call f1 through pointer

  fp = &f2;   // Point to f2
  (*fp)();     // Call f2 through pointer


  i = 2;
  fp = fparr[i];  // Assign pointer array element to 'fp'
  (*fp)();        // then call function f3() thru 'fp'

}



