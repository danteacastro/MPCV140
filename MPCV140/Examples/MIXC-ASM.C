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

/*
   This program demonstrates mixing C and assembler
   instructions in one source file. Please note:

   1. ASMFUNC1 is an assembler label that can be
      called as a C function. You can only pass
      parameters through WREG and FSR whic are volatile.
      A RETURN instruction must be explicitly added by user.

   2. ASMFUNC2 is a C function with assembler language
      body. This approach is preferred since parameters
      can be easily passed & preserved throughout the
      function. Also a RETURN is automatically coded
      by the compiler.

   3. 'addthem()' is a C function that is called from
      the inline assembler section in main(). Parameters
      are passed through WREG and FSR. The return value
      is placed in the W register.

   4. In assembler references to registers in Bank 1
      you must:  a) Make sure you RP0 is set.
                 b) Mask the register name with 0x7F
                    (otherwise you'll get a warning).
*/

#include <16c64.h>

int addthem(void);
void ASMFUNC1();
void ASMFUNC2(char c);


void main()
{
 int addresult;

 TRISB = 0x00;
 WREG = 0x3A;   // Pass parameters in WREG
 ASMFUNC1();    // Calling assembler from C
 ASMFUNC2(0xAA);   // calling assembler with parameter

#asm
   MOVLW 0x55
   MOVWF FSR        ;1st number in FSR
   MOVLW 0xAA       ;2nd number in WREG
   call addthem
   MOVWF addresult  ;result returned in WREG
#endasm
}
 
int addthem(void)
{
  return(WREG + FSR);
}

void ASMFUNC2(char c)
{
#asm
        BSF STATUS,RP0     ;Select bank 1
        MOVLW 00           ;Make PORTC output
        MOVWF TRISC&0x7F   ;Mask with 0x7F to suppress warning
        BCF STATUS,RP0
        MOVF c,W
        MOVWF PORTC   ; Output value to port
#endasm
}

#asm
ASMFUNC1:
        BCF STATUS, RP0
        CLRWDT
        MOVWF PORTB   ; Parameter 0x3A in WREG
        RETURN        ; Must be added by user
#endasm

