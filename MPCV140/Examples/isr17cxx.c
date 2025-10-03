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
*/
// This example demonstrates writing interrupt
// service routines for the PIC17C42. The technique
// is similar for all 17CXX processors.
//

//#define NOLONG         // Uncomment if not using 'long' variables
#include <17C42.h>


///////////////////////////////////////////////////////////

void __PIV()
{
 SaveContext();

 if (PIR.RBIF)
   {
     // Code for "change on PORTB"
   }
 if (PIR.TMR3IF)
   {
     // Code for "TMR3 interrupt"
   }
 if (PIR.TMR2IF)
   {
     // Code for "TMR2 interrupt"
   }
 if (PIR.TMR1IF)
   {
     // Code for "TMR1 interrupt"
   }
 if (PIR.CA2IF)
   {
     // Code for "Capture 1 interrupt"
   }
 if (PIR.CA1IF)
   {
     // Code for "Capture 2 interrupt"
   }
 if (PIR.TXIF)
   {
     // Code for "Serial transmit interrupt"
   }
 if (PIR.RCIF)
   {
     // Code for "Serial receive interrupt"
   }

 RestoreContext();
}

///////////////////////////////////////////////////////////

void __INT()
{
 SaveContext();

 // Code for handling external interrupt

 RestoreContext();
}

///////////////////////////////////////////////////////////

void __TMR0()
{
 SaveContext();

 // Code for handling TMR0 overflow interrupt

 RestoreContext();
}

///////////////////////////////////////////////////////////

void __RTpin()
{
 SaveContext();

 // Code for handling RT pin interrupt

 RestoreContext();
}

///////////////////////////////////////////////////////////

void main()
{
  //  Disable Global interrupt
  CPUSTA.GLINTD =  1;

  // Mask off unwanted interrupts and
  // enable desired ones

  // Enable Global interrupt
  CPUSTA.GLINTD = 0;

  while(1)
    {
       // Main loop
    }
} // main

