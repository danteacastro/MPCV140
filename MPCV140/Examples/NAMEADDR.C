#pragma option v;
#include <16c57.h>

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


  This example shows the use of named-address space.
  Variables declared with 'register' are placed in
  the locations 09-0Fh that need no bank switching
  instructions. This generates shorter code and is useful
  for timing critical portions of the program.

  NOTE: The program #includes 16C57N.H which is a slightly
        modified version of the original header file 16C57.H
*/

unsigned int register a1, a2, a3, a4, a5, a6;   // in unbanked 'register' space
unsigned int n1 , n2;  // These will go to general RAM since they are unnamed
unsigned int register a7, a8;  // a8 will go to general RAM and give warning
                               // since it is more than the unbanked 'register'
                               // space can handle
int b1, b2, b3;
int x1,x2,x3,x4,x5,x6,x7,x8,x9,x10,x11,x12,x13,x14, x15;
int x16, x17, x18, x19, x20, x21, x22, x23, x24, x25, x26;

// Since banks 0 and 1 are full now AND 'bank2' is named,
// the following variables will go to bank 3 which is unnamed
// and considered general purpose RAM.

int  x27, x28, x29, x30, x31, x32, x33;
int fill[9];  // Fills remaining space in bank 3;
char bank2 c;  // bank2 space
int register h; // Should go to 'bank2' since it's the only space available
                // and will give a warning.

void main()
{
  /* No bank switching for accessing 'a1' (register space) */
  for (a1=0 ; a1<10 ; a1++)
  {
    c = a1+1;
  }
}

