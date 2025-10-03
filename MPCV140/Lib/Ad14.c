#pragma library
#pragma option +l;
/*
        MPC Code Development System
        A/D Library for 14-bit core PIC16Cxx V1.20

                          AD14.H

        (c) Copyright 1995,96   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

   These routines may be adapted for any purpose when
   used with the MPC Code Development System.  No
   warranty is implied or given as to their usability
   for any purpose.

*/


////////////////////////////////////////////////////////////////


void Select_A2D_Ch(registerx channel)
{
  ADCON0 &= 0b11000111;  // Deselect old channel
  ADCON0 |= channel;     // Select new channel
}

////////////////////////////////////////////////////////////////

unsigned char ConvertAD(void)
{
  START_CONVERSION;
  while(!DONE_CONVERSION);
  return ADRES;
}
////////////////////////////////////////////////////////////////

#pragma endlibrary

