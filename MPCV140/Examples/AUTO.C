#pragma option v;
/*
   These routines may be adapted for any purpose when
   used with the MPC Code Development system.  No
   warranty is implied or given as to their usability
   for any purpose.

        (c) Copyright 1995

        Byte Craft Limited
        Waterloo, Ontario
        Canada N2J 4E4
        (519) 888-6911

        Sherif Abdel-Kader


   This program shows how to use local 'auto' variables with
   minimal RAM usage.
*/

#include <16c54.h>
#include <math.h>

void Func1(void);
void Func2(registerw c);

/* Declare a scratch pad area for 'auto' variable use */
int  I0, I1;    // For int, char, bits.
long L0;        // For long


void main()
{
 Func1();
 Func2('E');
}


void Func1(void)
{
 int   i        @ I0;    // Re-use I0
 char ch        @ I1;    // Re-use I1
 long  l        @ L0;    // Re-use L0

 for (i=0, ch='A'; i<26 ; i++, ch++)
  {
   PORTB = ch;
   l = ch*i;
  }
}

void Func2(registerw c)
{
 char ch        @ I0;    // Re-use I0
 long m         @ L0;    // Re-use L0
 ch = c + 1;

}

