#ifndef __16C711_H
#define __16C711_H
/*
        MPC Code Development System
        Header file for PIC16C711

                        16C711.H

        (c) Copyright 1995   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

V1.00 SAK Release version
V1.01 AL  14/10/97 Revised RAM declarations
V1.02 AL  08/06/98 Modified Save/RestoreContext, now saving PCLATH
V1.03 AL  12/11/99 modified to support RAM aliasing
*/

// Processor core
#pragma has PIC14;

// Processor type
#pragma has PIC16C711;

// Reset and interrupt vectors
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x0004;

// ROM and RAM size/starting address
#define MAXROM 0x400   // Total program memory space ( 1K words)
#define MAXB0  0x50    // Total bank 0   file space  ( 80 bytes)

#pragma memory ROM [MAXROM - 0x05] @ 0x05;

#ifdef NOLONG
#pragma memory RAM [MAXB0 - 0x14] @ 0x14,0x94;
#else
#pragma memory RAM [MAXB0 - 0x1C] @ 0x1C,0x9C;
#endif

char temp_WREG     @  0x0C,0x8C;   // also @ 0x8C
char __WImage      @  0x0D,0x8D;
char temp_WImage   @  0x0E,0x8E;
char temp_STATUS   @  0x0F,0x8F;
char temp_FSR      @  0x10,0x90;
char __FSRImage    @  0x11,0x91;
char temp_FSRImage @  0x12,0x92;
char temp_PCLATH   @  0x13,0x93;

#ifndef NOLONG
  long __longAC      @  0x14,0x94;
  char __longAC_L    @  0x14,0x94;
  char __longAC_H    @  0x15,0x95;
  long __longIX      @  0x16,0x96;
  char __longIX_L    @  0x16,0x96;
  char __longIX_H    @  0x17,0x97;
  char temp_longAC_L @  0x18,0x98;
  char temp_longAC_H @  0x19,0x99;
  char temp_longIX_L @  0x1A,0x9A;
  char temp_longIX_H @  0x1B,0x9B;
#endif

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
#pragma portrw ADCON0 @ 0x08;
#pragma portrw ADRES  @ 0x09;
#pragma portrw PCLATH @ 0x0A,0x8A;
#pragma portrw INTCON @ 0x0B,0x8B;

// Special-purpose registers, Bank 1
#pragma portrw OPTION @ 0x81;
#pragma portrw TRISA  @ 0x85;
#pragma portrw TRISB  @ 0x86;
#pragma portrw ADCON1 @ 0x88;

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
#define AIN0   0
#define AIN1   1
#define AIN2   2
#define AIN3   3
#define VREF   3
#define T0CKI  4

// PORTB register bits (special pins only)
#define INT    0

//ADCON0 register bits
#define ADON   0
#define ADIF   1
#define GO     2
#define DONE_  2
#define CHS0   3
#define CHS1   4
#define ADCS0  6
#define ADCS1  7

// INTCON register bits
#define RBIF   0
#define INTF   1
#define T0IF   2
#define RBIE   3
#define INTE   4
#define T0IE   5
#define PEIE   6
#define GIE    7

// OPTION register bits
#define PS0    0
#define PS1    1
#define PS2    2
#define PSA    3
#define T0SE   4
#define RTE    4
#define T0CS   5
#define RTS    5
#define INTEDG 6
#define RBPU_  7

//ADCON1 register bits
#define PCFG0  0
#define PCFG1  1


/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

#ifdef NOLONG
  #asm
    MACRO PUSH
        MOVWF temp_WREG  ; Goes to 0x0C or 0x8C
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
        MOVWF temp_WREG  ; Goes to 0x0C or 0x8C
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
