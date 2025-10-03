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

   This program illustrates implementing a multi-level
   stack for function nesting on the PIC16C5x. It is
   a compilation of application note 527 in Microchip's
   Embedded Control Handbook.

NOTES:
     1) This will only work if the functions
        lie in the lower half of program memory
        page 0 (the first 256 bytes).

     2) If you modify FSR during the routines
        make sure you save it and restore it.
        FSR is used as the stack pointer.

     3) 'Stack' must be declared first thing in your
        program so it is allocated somewhere between
        0x08 - 0x0F.

     4) All functions used here are of type
        "void", i.e. cannot return values.

*/
#include <16C57.h>

#define NEST_LEVEL  5               // 5 Levels of nesting

// MUST BE DECLARED FIRST THING IN YOUR PROGRAM
unsigned int Stack[NEST_LEVEL];     // Function call stack

void func1(void);
void func2(void);
void func3(void);

#asm
      ;---- Code to Call Functions ----;

    MACRO _fcall FUNC
      ;Save PC on stack
          movf  PC,W
          movwf INDF

      ;Increment Stack pointer
          INCF  FSR

      ;Goto function
          goto  FUNC
    ENDM

RET:  ;---- Code to Return from Functions ----;

      ;Decrement Stack Pointer
          decf  FSR

      ;Restore program counter
          movlw  3 ;Step over _fcall instructions
          addwf  INDF,W
          movwf  PC
#endasm


#define FCALL(func) #asm( _fcall func)   // Function call
#define RETURN goto RET                  // RETURN

void main()
{
 FSR = Stack;  // Let FSR point to STACK

 __TRIS(0x00,PORTB);
 PORTB = 0xFF;
 FCALL(func1);    // Function call
 PORTB = 0xF0;
}


void func1(void)
{

  PORTB = 1;

  FCALL (func2);

  PORTB = 1;

  RETURN;
}

void func2(void)
{
  PORTB = 2;
  FCALL (func3);

  PORTB = 2;
  RETURN;
}

void func3(void)
 {
  PORTB = 3;
  RETURN;
 }

