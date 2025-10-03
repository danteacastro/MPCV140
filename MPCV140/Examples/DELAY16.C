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

An example on using the delay functions.

If you are using BCLINK, you can remove the #include <delay16.lib>
and compile the library separately.

*/

#include <17c42.h>

#include <delay16.h>

void main()
{
 DDRB = 0x00;

 PORTB = 0xFF;
 Delay_Ms_16MHz(100);
 PORTB = 0x00;
}

#include <delay16.lib>

