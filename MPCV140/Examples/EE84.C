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
*/

/*
   This program demonstrates writing to and reading
   from the data EEPROM on the PIC16C84. It detects
   the end of a write operation by polling the WR bit
   in the EECON1 register.

   The program uses the routines in MPC14.LIB and the
   header EE14.H must be included.
*/ 


#include <16C84.h>
#include <ee14.h>

void main()
{
  unsigned int addr, data;

  data = 0x18;   // Data to be written/read
  addr = 0x00;   // Address to write to

//-------------- EEPROM  WRITE ----------------
  Write_EEProm(addr,data);
  while(EEProm_Writing);  // Wait till data written
  Disable_EE_WR;     // Good practice if no more writes

//--------------- EEPROM READ ----------------
  data = Read_EEProm(addr);

  TRISB = 0x00;
  PORTB = data;      // Port B is connected to LEDs
  while(1);          // To pause program on emulator
} // main()

#include <ee14.lib>

