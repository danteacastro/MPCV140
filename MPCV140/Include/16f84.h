#ifndef __16F84_H
#define __16F84_H

/*
 * MPC Code Development System
 * Header file for PIC16F84
 * 
 * 16F84.H
 * 
 * (c) Copyright 1997   Byte Craft Limited
 * 421 King St.N., Waterloo, ON, Canada, N2J 4E4
 * 
 * V1.00 27/11/97 AL initial version
 * V1.01 June 8,1998  AL Modified Save/RestoreContext, now saves PCLATH
 * V1.02 September 11, 1998 NG added NOLONG_ISR conditional compile
 * V1.03 AL 12/11/99 modified to support RAM aliasing
 * V1.04 AL 14/06/00 Fixed MAXRAM
 */

// Processor core
#pragma has PIC14;

// Processor type
#pragma has PIC16C84A; /* implemented in the compiler as 16C84A */

// Reset and interrupt vectors
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x0004;

// ROM and RAM size/starting address
#define MAXROM 0x400   // Total program memory space (1K words)
#define MAXRAM 0x50    // Total register file (48 bytes)
#pragma memory ROM [MAXROM - 0x05]  @ 0x05;

#if defined(NOLONG)
#define RAMSTART 0x14,0x94
#define RAMSIZE MAXRAM-0x14

  char temp_WREG     @  0x0C;
  char __WImage      @  0x0D;
  char temp_WImage   @  0x0E;
  char temp_STATUS   @  0x0F;
  char temp_FSR      @  0x10;
  char __FSRImage    @  0x11;
  char temp_FSRImage @  0x12;
  char temp_PCLATH   @  0x13;

#endif

#if defined(NOLONG_ISR)
#define RAMSTART  0x18,0x98
#define RAMSIZE MAXRAM-0x18

  char temp_WREG     @  0x0C;
  char __WImage      @  0x0D;
  char temp_WImage   @  0x0E;
  char temp_STATUS   @  0x0F;
  char temp_FSR      @  0x10;
  char __FSRImage    @  0x11;
  char temp_FSRImage @  0x12;
  char temp_PCLATH   @  0x13;

  long __longAC      @  0x14;
  char __longAC_L    @  0x14;
  char __longAC_H    @  0x15;
  long __longIX      @  0x16;
  char __longIX_L    @  0x16;
  char __longIX_H    @  0x17;
#endif

#if !defined(NOLONG) && !defined(NOLONG_ISR)
#define RAMSTART 0x1C,0x9C
#define RAMSIZE MAXRAM-0x1C
  char temp_WREG     @  0x0C;
  char __WImage      @  0x0D;
  char temp_WImage   @  0x0E;
  char temp_STATUS   @  0x0F;
  char temp_FSR      @  0x10;
  char __FSRImage    @  0x11;
  char temp_FSRImage @  0x12;
  char temp_PCLATH   @  0x13;

  long __longAC      @  0x14;
  char __longAC_L    @  0x14;
  char __longAC_H    @  0x15;
  long __longIX      @  0x16;
  char __longIX_L    @  0x16;
  char __longIX_H    @  0x17;

  char temp_longAC_L @  0x18;
  char temp_longAC_H @  0x19;
  char temp_longIX_L @  0x1A;
  char temp_longIX_H @  0x1B;
#endif

#pragma memory RAM [RAMSIZE] @ RAMSTART;

// Working (W) register
registerw  WREG;

// Special-purpose registers, Bank 0
#pragma portrw INDF   @ 0x00,0x80;
#pragma portrw TMR0   @ 0x01;
#pragma portrw PCL    @ 0x02,0x82;
#pragma portrw STATUS @ 0x03,0x83;
#pragma portrw FSR    @ 0x04,0x84;
#pragma portrw PORTA  @ 0x05;
#pragma portrw PORTB  @ 0x06;
#pragma portrw EEDATA @ 0x08;
#pragma portrw EEADR  @ 0x09;
#pragma portrw PCLATH @ 0x0A,0x8A;
#pragma portrw INTCON @ 0x0B,0x8B;

// Special-purpose registers, Bank 1
#pragma portrw OPTION @ 0x81;
#pragma portrw TRISA  @ 0x85;
#pragma portrw TRISB  @ 0x86;
#pragma portrw EECON1 @ 0x88;
#pragma portrw EECON2 @ 0x89;

// STATUS register bits
#define C      0
#define DC     1
#define Z      2
#define PD_    3
#define TO_    4
#define RP0    5
#define RP1    6
#define IRP    7

// PORTA register bits (special pins only)
#define T0CKI  4

// PORTB register bits (special pins only)
#define INT    0

// INTCON register bits
#define RBIF   0
#define INTF   1
#define T0IF   2
#define RBIE   3
#define INTE   4
#define T0IE   5
#define EEIE   6
#define GIE    7

// OPTION register bits
#define PS0    0
#define PS1    1
#define PS2    2
#define PSA    3
#define T0SE   4
#define RTE    4  // Old name
#define T0CS   5
#define RTS    5  // Old name
#define INTEDG 6
#define RBPU_  7

// EECON1 register bits
#define RD     0
#define WR     1
#define WREN   2
#define WRERR  3
#define EEIF   4


/* RETFIE macro */
#define __RETFIE() #asm ( retfie)


#if defined(NOLONG) || defined(NOLONG_ISR)
  #asm
    MACRO PUSH
        MOVWF temp_WREG  ; Goes to 0x0C
        SWAPF STATUS, W
        MOVWF temp_STATUS
        MOVF  __WImage,W
        MOVWF temp_WImage
        MOVF  FSR, W
        MOVWF temp_FSR
        MOVF  __FSRImage, W
        MOVWF temp_FSRImage
        MOVF  PCLATH, W
        MOVWF temp_PCLATH   ; PCLATH
    ENDM

    MACRO POP
        MOVF  temp_PCLATH, W
        MOVWF PCLATH
        MOVF  temp_FSRImage, W
        MOVWF __FSRImage
        MOVF  temp_WImage, W
        MOVWF __WImage
        MOVF  temp_FSR, W
        MOVWF FSR
        SWAPF temp_STATUS, W
        MOVWF STATUS
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W
    ENDM
  #endasm
#else
  #asm
    MACRO PUSH
        MOVWF temp_WREG  ; Goes to 0x0C
        SWAPF STATUS, W
        MOVWF temp_STATUS
        MOVF  __WImage,W
        MOVWF temp_WImage
        MOVF  FSR, W
        MOVWF temp_FSR
        MOVF  __FSRImage, W
        MOVWF temp_FSRImage
        MOVF  PCLATH, W
        MOVWF temp_PCLATH   ; PCLATH
        MOVF  __longAC_L, W
        MOVWF temp_longAC_L
        MOVF  __longAC_H, W
        MOVWF temp_longAC_H
        MOVF  __longIX_L, W
        MOVWF temp_longIX_L
        MOVF  __longIX_H, W
        MOVWF temp_longIX_H
    ENDM

    MACRO POP
        MOVF  temp_longIX_H, W
        MOVWF __longIX_H
        MOVF  temp_longIX_L, W
        MOVWF __longIX_L
        MOVF  temp_longAC_H, W
        MOVWF __longAC_H
        MOVF  temp_longAC_L, W
        MOVWF __longAC_L
        MOVF  temp_PCLATH, W
        MOVWF PCLATH
        MOVF  temp_FSRImage, W
        MOVWF __FSRImage
        MOVF  temp_WImage, W
        MOVWF __WImage
        MOVF  temp_FSR, W
        MOVWF FSR
        SWAPF temp_STATUS, W
        MOVWF STATUS
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W
    ENDM
  #endasm
#endif

#define SaveContext()     #asm " PUSH"
#define RestoreContext()  #asm " POP"

#endif /* __16F84_H */
