#ifndef __16C554_H
#define __16C554_H
/*
        MPC Code Development System
        Header file for PIC16C554

                        16C554.H

        (c) Copyright 1995,96   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

Revision history
----------------
 V1.00  June 20,1996  SAK   Release version
 V1.01  June 05,1998  AL    Modified Save/RestoreContext, it now saves PCLATH
 V1.02  July 27,1998  AL    Changed compiler temp variable allocation
 V1.03  12/11/99      AL    Modified to support RAM aliasing
*/

// Processor core
#pragma has PIC14;

// Procssor type
#pragma has PIC16C554;

// Reset and Interrupt vectors
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x0004;

// ROM and RAM size/starting address
#define MAXROM  0x200   // Total program memory space (512 words)
#define MAXB0   0x70    // Register file Bank 0 space (112 bytes)
#pragma memory ROM [MAXROM - 0x05]  @ 0x05;

#pragma memory RAM [MAXB0  - 0x20]  @ 0x20;

char temp_WREG;
char __WImage;
char temp_WImage;
bits temp_STATUS;
char temp_FSR;
char __FSRImage;
char temp_FSRImage;
char temp_PCLATH;

#ifndef NOLONG
  long __longAC;
  char __longAC_L    @  __longAC;
  char __longAC_H    @  __longAC+1;
  long __longIX;
  char __longIX_L    @  __longIX;
  char __longIX_H    @  __longIX+1;
  char temp_longAC_L;
  char temp_longAC_H;
  char temp_longIX_L;
  char temp_longIX_H;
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
#define RTE     4  // Old name
#define T0SE    4
#define RTS     5  // Old name
#define T0CS    5
#define INTEDG  6
#define RBPU_   7

// PCON register bits
#define POR_    1

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

#ifdef NOLONG
#asm
    MACRO PUSH
        BTFSC STATUS,RP0
        GOTO  _SET_RP0_TEMP
        MOVWF temp_WREG        ; to 0x20
        SWAPF STATUS,W         ;STATUS into W, swapped
        MOVWF temp_STATUS      ;Save swapped STATUS
        GOTO  _RP0_TEMP_END
_SET_RP0_TEMP
        BCF   STATUS,RP0       ;
        MOVWF temp_WREG        ; to 0x20
        SWAPF STATUS,W         ;STATUS into W, swapped
        MOVWF temp_STATUS      ;Save swapped STATUS
        BSF   temp_STATUS,1    ;RP0 is at bit 1 when STATUS is swapped
_RP0_TEMP_END
        MOVF  __WImage,W
        MOVWF temp_WImage      ;Save W image
        MOVF  FSR,W
        MOVWF temp_FSR         ;Save FSR
        MOVF  __FSRImage,W
        MOVWF temp_FSRImage    ;Save __FSRImage
        MOVF  PCLATH,W
        MOVWF temp_PCLATH      ;Save PCLATH
    ENDM
#endasm
#else
#asm
    MACRO PUSH
        BTFSC STATUS,RP0
        GOTO  _SET_RP0_TEMP
        MOVWF temp_WREG        ; to 0x20
        SWAPF STATUS,W         ;STATUS into W, swapped
        MOVWF temp_STATUS      ;Save swapped STATUS
        GOTO  _RP0_TEMP_END
_SET_RP0_TEMP
        BCF   STATUS,RP0       ;
        MOVWF temp_WREG        ; to 0x20
        SWAPF STATUS,W         ;STATUS into W, swapped
        MOVWF temp_STATUS      ;Save swapped STATUS
        BSF   temp_STATUS,1    ;RP0 is at bit 1 when STATUS is swapped
_RP0_TEMP_END
        MOVF  __WImage,W
        MOVWF temp_WImage      ;Save W image
        MOVF  FSR,W
        MOVWF temp_FSR         ;Save FSR
        MOVF  __FSRImage,W
        MOVWF temp_FSRImage    ;Save __FSRImage
        MOVF  PCLATH,W
        MOVWF temp_PCLATH      ;Save PCLATH
        MOVF  __longAC_L,W
        MOVWF temp_longAC_L    ;Lo byte of __longAC
        MOVF  __longAC_H,W
        MOVWF temp_longAC_H    ;Hi byte of __longAC
        MOVF  __longIX_L,W
        MOVWF temp_longIX_L    ;Lo byte of __longIX
        MOVF  __longIX_H,W
        MOVWF temp_longIX_H    ;Hi byte of __longIX
    ENDM
#endasm
#endif

#ifdef NOLONG
#asm
    MACRO POP
        BCF   STATUS,RP0     ;temp_XXX are in bank 0
        MOVF  temp_PCLATH
        MOVWF PCLATH        ;Restore PCLATH
        MOVF  temp_WImage    ;
        MOVWF __WImage      ;Restore __WImage
        MOVF  temp_FSR,W
        MOVWF FSR           ;Restore FSR
        MOVF  temp_FSRImage
        MOVWF __FSRImage    ;Restore __FSRImage
        SWAPF temp_STATUS,W
        MOVWF STATUS        ;Restore STATUS (including RP0)
        BCF   STATUS,RP0    ;Clear RP0 again to restore W !!
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W   ;Restore W
        BTFSC temp_STATUS,1 ;RP0 is at bit 1 when STATUS is swapped
        BSF   STATUS,RP0
    ENDM
#endasm
#else
#asm
    MACRO POP
        BCF   STATUS,RP0    ;temp_XXX are in bank 0
        MOVF  temp_longIX_H,W
        MOVWF __longIX_H    ;Restore hi of __longIX
        MOVF  temp_longIX_L,W
        MOVWF __longIX_L    ;Restore lo of __longIX
        MOVF  temp_longAC_H,W
        MOVWF __longAC_H    ;Restore hi of __longAC
        MOVF  temp_longAC_L,W
        MOVWF __longAC_L    ;Restore lo of __longAC
        MOVF  temp_PCLATH
        MOVWF PCLATH        ;Restore PCLATH
        MOVF  temp_WImage
        MOVWF __WImage      ;Restore __WImage
        MOVF  temp_FSR,W
        MOVWF FSR           ;Restore FSR
        MOVF  temp_FSRImage
        MOVWF __FSRImage    ;Restore __FSRImage
        SWAPF temp_STATUS,W
        MOVWF STATUS        ;Restore STATUS (including RP0)
        BCF   STATUS,RP0    ;Clear RP0 again to restore W !!
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W   ;Restore W
        BTFSC temp_STATUS,1 ;RP0 is at bit 1 when STATUS is swapped
        BSF   STATUS,RP0
    ENDM
#endasm
#endif

/*
        SaveContext will save compiler variables, CPU context
        registers and also setup memory management for entering
        interrupt handling routines
*/
#define SaveContext()     #asm " PUSH"

/*
        RestoreContext restores compiler variables, CPU context
        and memory management registers for returning from 
        interrupt handling routines
*/
#define RestoreContext()  #asm " POP"

#endif
