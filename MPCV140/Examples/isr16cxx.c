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

 This example demonstrates writing interrupt
 service routines for the PIC16Cxx family.
 The technique is the same for PIC14xxx as well.
*/

//#define NOLONG     // uncomment this if not using 'long' variables
#include <16C74.h>

void handle_PORTB();
void handle_EXTERN();
void handle_TMR0();


///////////////////////////////////////////////////////////

void __INT(void)
{

  SaveContext();

  if (INTCON.RBIF)
  { // Change on RB<7:4>
    INTCON.RBIF = 0; // Clear RBIF
    handle_PORTB();  // Call handler
  } // if

  if (INTCON.INTF)
  { // External int.
    INTCON.INTF = 0; // Clear INTF
    handle_EXTERN(); // Call handler
  } // if

  if (INTCON.T0IF)
  { // TMR0 overflowed
    INTCON.T0IF = 0; // Clear T0IF
    handle_TMR0();   // Call handler
  } // if

 RestoreContext();
}

///////////////////////////////////////////////////////////

void main()
{
 int i, j;

  // Mask and clear all interrupts
     INTCON = 0;
     PIR1 = 0;
     PIE1 = 0;

     TRISB =0xF0;
     OPTION = 0xD7;

  // Enable desired interrupts
     INTCON.RBIE = 1;      // Change on PORTB
     INTCON.INTE = 1;      // External interrupt
     INTCON.T0IE = 1;      // Timer 0 overflow interrupt

  // Enable unmasked interrupts
     INTCON.GIE = 1;       // Global interrupt enable

  // Loop until an interrupt occurs
     while(1)
       {
       }
} // main

///////////////////////////////////////////////////////////

void handle_PORTB()
{
  // Code for handling PORTB change interrupt
  //
}

///////////////////////////////////////////////////////////

void handle_EXTERN()
{
  // Code for handling external interrupt
  //
}

///////////////////////////////////////////////////////////

void handle_TMR0()
{
  // Code for handling TMR0 overflow interrupt
  //
}
//////////////////////////////////////////////////////////


