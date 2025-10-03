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

If you are using BCLINK, you can remove the #include <delay14.lib>
and compile the library separately.

*/

#include <16c74.h>

#include <delay14.h>

void main()
{
 TRISB = 0x00;

 PORTB = 0xFF;
 Delay_Ms_16MHz(100);
 Delay_Ms_16MHz(100);
 Delay_Ms_16MHz(100); 
Delay_Ms_16MHz(100);
Delay_Ms_16MHz(100);
Delay_Ms_16MHz(100);
Delay_Ms_16MHz(100);
Delay_Ms_16MHz(100);
Delay_Ms_16MHz(100);
Delay_Ms_16MHz(100);
 PORTB = 0x00;
  while(1); // trap on ICE
}

#include <delay14.lib>

