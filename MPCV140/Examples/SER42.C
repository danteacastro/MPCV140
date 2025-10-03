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
  PIC17C42 in asynchronous mode using polling. The program reads a
  character 'ch' off the serial port and sends it back.

  You can removed the #include <ser16.lib> and use BCLINK to link
  the library with the program.
*/

#include <17c42.h>
#include <ser16.h>

void main()
{
  char ch;

while(1)
 {
  Setup_Async_Mode(25);  // (9600 baud @ 16MHz input clock)
  ch = Receive();        // Receive character 'ch'
  Transmit(ch);          // Transmit it back
 }
}

#include <ser16.lib>

