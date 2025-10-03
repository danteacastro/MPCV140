#ifndef __16C558_H
#define __16C558_H
/*
        MPC Code Development System
        Header file for PIC16C558

                        16C558.H

        (c) Copyright 1996     Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

Revision History
----------------
V1.00  June 20,1996 SAK Release version
V1.01  June 08,1998 AL  Modified Save/RestoreContext, now saving PCLATH
V1.02  12/11/99     AL  Modified to support RAM aliasing
*/

// Processor core
#pragma has PIC14;

// Procssor type
#pragma has PIC16C558;

// Reset and Interrupt vectors
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x0004;

// ROM and RAM size/starting address
#define MAXROM  0x800   // Total program memory space ( 2K words)
#pragma memory ROM [MAXROM - 0x05]  @ 0x05;

/* Data Memory */
#ifdef NOLONG  /*no 16 bit variables used*/
/*      bank0 goes from 0x20 to 0x7F
        7 bytes of bank 0 ram are reserved for the compiler
*/
#define B0START 0x20+7
#define B0SIZE 0x7F-B0START
#else   /* Normal case */
/*      bank0 goes from 0x20 to 0x7F
        15 bytes of bank 0 ram are reserved for the compiler
*/
#define B0START 0x20+15
#define B0SIZE 0x80-B0START
#endif

/*
        one byte of RAM bank 1 is reserved for the compiler
*/
#define B1START 0xA0+1
#define B1SIZE 0xC0-B1START
#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;

char temp_WREG     @  0x20;  // Also 0xA0
char __WImage      @  0x21;
char temp_WImage   @  0x22;
char temp_STATUS   @  0x23;
char temp_FSR      @  0x24;
char __FSRImage    @  0x25;
char temp_FSRImage @  0x26;
char temp_PCLATH   @  0x27;

#ifndef NOLONG
  long __longAC      @  0x28;
  char __longAC_L    @  0x28;
  char __longAC_H    @  0x29;
  long __longIX      @  0x2A;
  char __longIX_L    @  0x2A;
  char __longIX_H    @  0x2B;
  char temp_longAC_L @  0x2C;
  char temp_longAC_H @  0x2D;
  char temp_longIX_L @  0x2E;
  char temp_longIX_H @  0x2F;
#endif

// Working (W) register
registerw  WREG;

// Special-purpose Registers, Bank 0
#pragma portrw INDF       @ 0x00,0x80;
#pragma portrw TMR0       @ 0x01;
#pragma portrw PCL        @ 0x02,0x82;
#pragma portrw STATUS     @ 0x03,0x83;
#pragma portrw FSR        @ 0x04,0x84;
#pragma portrw PORTA      @ 0x05;
#pragma portrw PORTB      @ 0x06;
#pragma portrw PCLATH     @ 0x0A,0x8A;
#pragma portrw INTCON     @ 0x0B,0x8B;

// Special-purpose Registers, Bank 1
#pragma portrw OPTION     @ 0x81;
#pragma portrw TRISA      @ 0x85;
#pragma portrw TRISB      @ 0x86;
#pragma portrw PCON       @ 0x8E;

// STATUS register bits
#define C       0
#define DC      1
#define Z       2
#define PD_     3
#define TO_     4
#define RP0     5
#define RP1     6
#define IRP     7

// PORTA register bits (only special pins)
#define T0CKI   4

// PORTB register bits (only special pins)
#define INT     0

//INTCON register bits
#define RBIF    0
#define INTF    1
#define T0IF    2
#define RBIE    3
#define INTE    4
#define T0IE    5
#define GIE     7

// OPTION register bits
#define PS0     0
#define PS1     1
#define PS2     2
#define PSA     3
#define T0SE    4
#define RTE     4  // Old name
#define T0CS    5
#define RTS     5  // Old name
#define INTEDG  6
#define RBPU_   7

// PCON register bits
#define POR_    1

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

#ifdef NOLONG
  #asm
    MACRO PUSH
        MOVWF temp_WREG  ; Goes to 0x20 or 0xA0
        SWAPF STATUS, W
        BCF   STATUS,RP0 ;Bank 0
        MOVWF temp_STATUS ;STATUS
        MOVF  __WImage,W
        MOVWF temp_WImage ;__WImage
        MOVF  FSR, W
        MOVWF temp_FSR    ; FSR
        MOVF  __FSRImage, W
        MOVWF temp_FSRImage ; __FSRImage
        MOVF  PCLATH, W
        MOVWF temp_PCLATH   ; PCLATH
    ENDM

    MACRO POP
        BCF   STATUS,RP0
        MOVF  temp_PCLATH, W
        MOVWF PCLATH
        MOVF  temp_FSRImage, W
        MOVWF __FSRImage
        MOVF  temp_WImage, W
        MOVWF __WImage
        MOVF  temp_FSR, W
        MOVWF FSR
        SWAPF temp_STATUS, W
        MOVWF STATUS        ;RP0 restored
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W  ;W restored
    ENDM
  #endasm
#else
  #asm
    MACRO PUSH
        MOVWF temp_WREG  ; Goes to 0x20 or 0xA0
        SWAPF STATUS, W
        BCF   STATUS,RP0 ;Bank 0
        MOVWF temp_STATUS ;STATUS
        MOVF  __WImage,W
        MOVWF temp_WImage ;__WImage
        MOVF  FSR, W
        MOVWF temp_FSR    ; FSR
        MOVF  __FSRImage, W
        MOVWF temp_FSRImage ; __FSRImage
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
        BCF   STATUS,RP0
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
        MOVWF STATUS       ;RP0 restored
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W  ;W restored
    ENDM
  #endasm
#endif

#define SaveContext()     #asm " PUSH"
#define RestoreContext()  #asm " POP"

#endif
