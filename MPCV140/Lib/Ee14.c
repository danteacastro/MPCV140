/*
        MPC Code Development System
        Data EEPROM Library for 14-bit core V1.11

                           EE14.LIB

        (c) Copyright 1995   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

   These routines may be adapted for any purpose when
   used with the MPC Code Development System.  No
   warranty is implied or given as to their usability
   for any purpose.


*/

#include <EE14.h>

extern bits EEADR;
extern bits EEDATA;
extern bits EECON1;
extern bits STATUS;
extern bits INTCON;
#ifndef RD
#define RD     0
#endif

#ifndef RP0
#define RP0    5
#endif

#ifndef GIE
#define GIE    7
#endif

#ifndef WREN
#define WREN   2
#endif


///////////////////////////////////////////////////

int Read_EEProm(registerw addr)
{
  EEADR = addr;     // Read from address
  EEProm_Rd;        // Do a 'read'
  return(EEDATA);   // Return value from data register
}

///////////////////////////////////////////////////

void Write_EEProm(registerx addr, registerw data)
{
  Enable_EE_WR;     // WREN=1

  EEDATA = data;    // Data in data register
  EEADR = addr;     // Write to addres

  STATUS.RP0 = 1;   // Set page 1 to access EECON1, EECON2
  INTCON.GIE=0;     // Disable interrupts
#asm
  MOVLW  55H        // Writing 0x55 must be followed
  MOVWF  09         // immediately by writing 0xAA
  MOVLW  0AAh       // to EECON2
  MOVWF  09
#endasm
  Do_EE_Write;      // Initiate Write
  INTCON.GIE = 1;   // Enable interrupts
}

///////////////////////////////////////////////////
