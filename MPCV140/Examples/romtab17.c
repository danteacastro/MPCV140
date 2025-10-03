#pragma option v;

/*
   These routines may be adapted for any purpose when
   used with the MPC Code Development system.  No
   warranty is implied or given as to their usability
   for any purpose.

        (c) Copyright 1995,96

        Byte Craft Limited
        Waterloo, Ontario
        Canada N2J 4E4
        (519) 888-6911

        Sherif Abdel-Kader


   This example demonstrates the use of ROM arrays.
*/

#include <17C44.h>


const char Str1[] = "Hello world";

const int ShortValues[] = {0,1,2,3,4,4,5,5,5,6,6,7,8,9,10};

const long LongValues[] = {0x0000,0x1111,0x2222,0x3333,0x4444,
                           0x4444,0x4444,0x5555,0x5555,0x5555,
                           0x6666,0x6666,0x7777,0x8888,0x9999,
                           0xAAAA};

unsigned int i;

char c;
int x;
long l;

void main(void)
{
 i=6;
 c = Str1[i];   /* c = 'w' */

 x = ShortValues[i];   /* x = 5 */

 l = LongValues[i];   /* l = 0x4444 */
}
