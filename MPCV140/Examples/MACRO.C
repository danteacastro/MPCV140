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

// Example on using assembler macros.
//

#include <16c74.h>

#asm
;--------------------------------------------------;
;This macro sets RAM locations starting at 'Addr'  ;
;and for a length of 'Len' to the value 'Value'    ;
;--------------------------------------------------;
  MACRO SetRAM  Addr, Len, Value

COUNT RMB 1
       MOVLW  Addr
       MOVWF  FSR       ;FSR = Starting address
       MOVLW  Len
       MOVWF  COUNT     ;COUNT = Len
       MOVLW  Value     ;W = value
\SR1                    ;while(1) {
       MOVWF  00        ;  RAM[FSR] = Value
       INCF   FSR       ;  FSR++
       DECFSZ COUNT     ;  if (--COUNT == 0) break;
       GOTO   \SR1      ;}

     ENDM
;--------------------------------------------------;
#endasm


void main()
{
  // Set bytes 10-1F in RAM to 0x55
  #asm " SetRAM  $10, 16, $55"

  while(1)
   {};
}

