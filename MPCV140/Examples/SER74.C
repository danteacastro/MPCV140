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


  This application note demonstrates te use of the serial port on the
  PIC16C74 in asynchronous mode using polling. The program reads a
  character 'ch' off the serial port and sends it back.
  The example is the same for all 14-bit core PICs that have a USART

  You can removed the #include <ser14.lib> at the end and instead use
  BCLINK to link the library with the program.
*/

#include <16C74.h>
#include <SER14.H>

#define BAUD9600_16MHZ  25

void main()
{
  char ch;
  Setup_Async_Mode(BAUD9600_16MHZ); // (9600 baud @ 16MHz input clock)

while(1)
 {
  ch = Receive();                   // Receive character 'ch'
  Transmit(ch);                     // Transmit it back
 }
}

#include <ser14.lib>


