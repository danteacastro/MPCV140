#pragma option v;
#pragma option f0;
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

/* PUTS.C   Example on using PUTS() for different messages */

#include <16C74.h>
char hog[0x50];
typedef unsigned int uint;

#define ITALIAN 0
#define ENGLISH 1
#define FRENCH  2
#define POLISH  3

char Msg1[] = "Bongiorno\r\n";
char Msg2[] = "Good Day\r\n";
char Msg3[] = "Bonjour\r\n";
char Msg4[] = "Dzen Dobry\r\n";


long Menu[] = {Msg1,Msg2,Msg3,Msg4};  /* Array of string addresses */

char far *ptr;    /* pointer to strings */


/**************************************************************************/

void putchar(char ch)
{
 PORTB = ch;
}

/**************************************************************************/

void puts(char far *p)
{
 while (*p )
  {
   putchar(*p);
   p++;
  }
}

/**************************************************************************/

void main(void)
{
 uint i;

 for( i=ITALIAN ; i<=POLISH ; i++ )  /* Print greetings in all 4 languages */
   {
    ptr = Menu[i];
    puts(ptr);
   }

}

/**************************************************************************/

