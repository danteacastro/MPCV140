/*
 * MPC Code Development System
 * Header file for PIC16CE623
 * 
 * 16CE625.H
 * 
 * (c) Copyright 1997   Byte Craft Limited
 * 421 King St.N., Waterloo, ON, Canada, N2J 4E4
 * 
 * Nadji Abd-El-Kerim Gali-Ngothe
 * 
 * V1.01 AL 01/99 Changed EESCL bit definition from 3 to 2
 * V1.02 AL 12/11/99 modified to support RAM aliasing
 */
// Processor core
#pragma has PIC14;

// Reset and interrupt vectors
#pragma vector __RESET @ 0x0000;  
#pragma vector __INT   @ 0x0004;  

// ROM and RAM size/starting address
#define MAXROM 0x800   // Total program memory space (2K words) 
#define ROMSTART 0x05  // Beginning of ROM 
#pragma memory ROM [MAXROM - ROMSTART ] @ ROMSTART;

/*Data Memory*/
#ifdef NOLONG  /*no 16 bit variables used*/
/*      bank0 goes from 0x20 to 0x7F
 *      3 bytes of unbanked ram and 5 bytes of banked ram
 *      are reserved for the compiler */
#define B0START (0x20+5)
#define NOBANKSIZE (0x10-3)
#else   /* Normal case */
/*      bank0 goes from 0x20 to 0x7F
 *      all 7 bytes of unbanked ram and 9 bytes of banked ram
 *      are reserved for the compiler */
#define B0START (0x20+9)
#define NOBANKSIZE (0x10-7)
#endif /* NOLONG */

#define B1START 0xA0
#define B0SIZE 0x70-B0START
#define B1SIZE 0xC0-B1START
#define NOBANKSTART 0x70,0xF0

#pragma memory RAM register [NOBANKSIZE] @ NOBANKSTART;
#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;

/*
BANK0 U=unbanked B=banked
 0x20                     0x7F
 |                        |
 |                   0x70 |
 |                   |    |
 v                   v    v
|BBBBBBBBBBBBBBBBBBBBUUUUUU|
|<>------------------<-->| 
 ^-- temp_WImage     ^-- temp_WREG           
     temp_STATUS         __WImage                
     temp_FSRImage       __FSRImage              
     temp_FSR            __longIX (2 bytes)      
     temp_PCLATH         __longAC (2 bytes)      
     temp_longIX (2 bytes)
     temp_longAC (2 bytes)
*/
    
char temp_WREG     @ 0x7F,0xFF;   
char __WImage      @ 0x7E,0xFE; 
char __FSRImage    @ 0x7D,0xFD; 

char temp_WImage   @ 0x20; 
char temp_STATUS   @ 0x21; 
char temp_PCLATH   @ 0x22; 
char temp_FSR      @ 0x23; 
char temp_FSRImage @ 0x24; 

#ifndef NOLONG
  long __longAC      @  0x7B,0xFB;
  char __longAC_L    @  0x7B,0xFB;
  char __longAC_H    @  0x7C,0xFC;
  long __longIX      @  0x79,0xF9;
  char __longIX_L    @  0x79,0xF9;
  char __longIX_H    @  0x7A,0xFA;

  char temp_longAC_L @  0x25; 
  char temp_longAC_H @  0x26; 
  char temp_longIX_L @  0x27; 
  char temp_longIX_H @  0x28; 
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
#pragma portrw PCLATH @ 0x0A,0x8A;
#pragma portrw INTCON @ 0x0B,0x8B;
#pragma portrw PIR1   @ 0x0C;
#pragma portrw CMCON  @ 0x1F;

// Special-purpose registers, Bank 1
#pragma portrw OPTION @ 0x81;
#pragma portrw TRISA  @ 0x85;
#pragma portrw TRISB  @ 0x86;
#pragma portrw PIE1   @ 0x8C;
#pragma portrw PCON   @ 0x8E;
#pragma portrw EEINTF @ 0x90;
#pragma portrw VRCON  @ 0x9F;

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
#define RA0     0
#define RA1     1
#define RA2     2
#define RA3     3
#define RA4     4


// PORTB register bits (special pins only)
#define RB0     0
#define RB1     1
#define RB2     2
#define RB3     3
#define RB4     4
#define RB5     5
#define RB6     6
#define RB7     7

// INTCON register bits
#define RBIF   0
#define INTF   1
#define T0IF   2
#define RBIE   3
#define INTE   4
#define T0IE   5
#define PEIE   6
#define GIE    7

// PIR1 register bit
#define CMIF    6

// CMCON register bit
#define CM0     0
#define CM1     1
#define CM2     2
#define CIS     3
#define C1OUT   6
#define C2OUT   7

// OPTION register bits
#define PS0    0
#define PS1    1
#define PS2    2
#define PSA    3
#define T0SE   4
#define T0CS   5
#define INTEDG 6
#define RBPU_  7

// TRISA register bits
#define TRISA0  0
#define TRISA1  1
#define TRISA2  2
#define TRISA3  3
#define TRISA4  4

// TRISB register bits
#define TRISB0  0
#define TRISB1  1
#define TRISB2  2
#define TRISB3  3
#define TRISB4  4
#define TRISB5  5
#define TRISB6  6
#define TRISB7  7


// PIE1 register bit
#define CMIE    6

// PCON register bits
#define BOR_ 0
#define POR_ 0

// EEINTF register bits
#define EEVDD   0
#define EESDA   1
#define EESCL   2


// VRCON register bits
#define VR0     0
#define VR1     1
#define VR2     2
#define VR3     3
#define VRR     5
#define VROE    6
#define VREN    7

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)


#if defined(NOLONG) || defined(NOLONG_ISR)
  #asm
    MACRO PUSH
        MOVWF temp_WREG  
        SWAPF STATUS, W
        BCF   STATUS,RP0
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
        MOVWF STATUS
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W
    ENDM
  #endasm
#else
  #asm
    MACRO PUSH
        MOVWF temp_WREG  
        SWAPF STATUS, W
        BCF   STATUS,RP0
        MOVWF temp_STATUS
        MOVF  __WImage,W
        MOVWF temp_WImage
        MOVF  FSR, W
        MOVWF temp_FSR
        MOVF  __FSRImage, W
        MOVWF temp_FSRImage
        MOVF  PCLATH, W
        MOVWF temp_PCLATH   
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
        MOVWF STATUS
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W
    ENDM
  #endasm
#endif

#define SaveContext()     #asm " PUSH"
#define RestoreContext()  #asm " POP"
