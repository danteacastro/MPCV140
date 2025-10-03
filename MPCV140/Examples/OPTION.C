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
*/

// This program shows ways to access the OPTION
// register on the PIC16C5X.
//

#include <16c54.h>

void main()
{
 // Passing a variable to __OPTION
 int x=0xA3;
 __OPTION(x);

 // Passing a literal to __OPTION
 __OPTION(0xA3);

 // Loading W then calling OPTION
 WREG = 0xA3;
 OPTION();
}

