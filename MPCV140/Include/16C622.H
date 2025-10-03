#ifndef __16C622_H
#define __16C622_H
/*
        MPC Code Development System
        Header file for PIC16C622        V1.13

                        16C622.H

        (c) Copyright 1995,96   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader
V1.13   AL  June 08 1998   Modified Save/RestoreContext, now saving PCLATH
V1.14   November 12 1999 AL  Modified to support RAM aliasing
*/

// Processor core
#pragma has PIC14;

// Procssor type
#pragma has PIC16C622;

// Reset and Interrupt vectors
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x0004;

// ROM and RAM size/starting address
#define MAXROM  0x800   // Total program memory space ( 2K words)
#define MAXB0   0x80    // Register file Bank 0 space (128 bytes)
#define MAXB1   0xC0    // Register file Bank 1 space (112 bytes)
#pragma memory ROM [MAXROM - 0x05]  @ 0x05;
#ifdef NOLONG
#pragma memory RAM [MAXB0  - 0x28]  @ 0x28;
#else
#pragma memory RAM [MAXB0  - 0x30]  @ 0x30;
#endif
#pragma memory RAM [MAXB1  - 0xA1]  @ 0xA1;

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
#pragma portrw PIR1       @ 0x0C;
#pragma portrw CMCON      @ 0x1F;

// Special-purpose Registers, Bank 1
#pragma portrw OPTION     @ 0x81;
#pragma portrw TRISA      @ 0x85;
#pragma portrw TRISB      @ 0x86;
#pragma portrw PIE1       @ 0x8C;
#pragma portrw PCON       @ 0x8E;
#pragma portrw VRCON      @ 0x9F;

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
#define AN0     0
#define AN1     1
#define AN2     2
#define VREF    2
#define AN3     3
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
#define PEIE    6
#define GIE     7

// PIR1 register bits
#define CMIF    6

// COMCON register bits
#define CM0     0
#define CM1     1
#define CM2     2
#define CIS     3
#define C1OUT   6
#define C2OUT   7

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

// PIE1 register bits
#define CMIE    6

// PCON register bits
#define BO_     0
#define POR_    1

// VRCON register bits
#define VR0     0
#define VR1     1
#define VR2     2
#define VR3     3
#define VRR     5
#define VROE    6
#define VREN    7


/* REFIE macro */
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
