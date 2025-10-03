#ifndef __17C42_H
#define __17C42_H
/*
        MPC Code Development System
        Header file for PIC17C42
                        17C42.H
        (c) Copyright 1995   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

Revision history:
-----------------
V1.12C  SAK   Removed extra RAM bank declaration.
V1.13   AL 03/03/98
        Code now starts at 0x0024, leaving more room for __PIV interrupt.
V1.14   AL 04/05/98
        Code now starts at 0x0021
V1.15   AL 19/05/98
        Save/RestoreContext now saves PCLATH
V1.16   AL 08/12/99
        Modified TXSTA and RCSTA bit field names
*/

// Processor core
#pragma has PIC16;

// Processor type
#pragma has PIC17C42;

// Interrupt vectors
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x0008;
#pragma vector __TMR0  @ 0x0010;
#pragma vector __RTCC  @ 0x0010;    // For compatibility
#pragma vector __RTpin @ 0x0018;
#pragma vector __PIV   @ 0x0020;

// Program Memory
#define MAXROM 0x800   // 2K  words
#pragma memory ROM [MAXROM - 0x21] @ 0x21;

/* Data Memory */
#ifdef NOLONG  /*no 16 bit variables used*/
/*      bank0 goes from 0x18 to 0xFF
        7 bytes of ram are reserved for the compiler */
#define B0START 0x18+7
#else   /* Normal case */
/*      bank0 goes from 0x18 to 0xFF
        15 bytes of ram are reserved for the compiler */
#define B0START 0x18+15
#endif /* NOLONG */
#define B0SIZE  0x100-B0START

#pragma memory RAM [B0SIZE] @ B0START;

// Special-purpose registers, Unbanked
#pragma portrw INDF0   @ 0x00;
#pragma portrw FSR0    @ 0x01;
#pragma portrw PCL     @ 0x02;
#pragma portrw PCLATH  @ 0x03;
#pragma portrw ALUSTA  @ 0x04;
#pragma portrw T0STA   @ 0x05;
#define RTCSTA T0STA           // For compatibility
#pragma portrw CPUSTA  @ 0x06;
#pragma portrw INTSTA  @ 0x07;
#pragma portrw INDF1   @ 0x08;
#pragma portrw FSR1    @ 0x09;
#pragma portrw WREG    @ 0x0A;
#define W WREG                 // For compatibility
#pragma portrw TMR0L   @ 0x0B;
#define RTCCL  TMR0L           // For compatibility
#pragma portrw TMR0H   @ 0x0C;
#define RTCCH  TMR0H           // For compatibility
#pragma portrw TBLPTRL @ 0x0D;
#pragma portrw TBLPTRH @ 0x0E;
#pragma portrw BSR     @ 0x0F;

#ifdef NOLONG  // No __longAc, __longIX or their temps.
char __WImage       @ 0x18;
char temp_WREG      @ 0x19;
char temp_ALUSTA    @ 0x1A;
char temp_BSR       @ 0x1B;
char temp_FSR0      @ 0x1C;
char temp_WImage    @ 0x1D;
char temp_PCLATH    @ 0x1E;
#else
// __WImage, for internal use by MPC
long __longAC       @ 0x18;   // Used in long calculations
char __longAC_L     @ 0x18;   // lo byte
char __longAC_H     @ 0x19;   // hi byte
char __WImage       @ 0x1A;   // Pseudo accumulator
long __longIX       @ 0x1B;   // Pseudo index register
char __longIX_L     @ 0x1B;   // lo byte
char __longIX_H     @ 0x1C;   // hi byte
// Temporary variables for saving context
char temp_ALUSTA    @ 0x1D;   // MOVFP
char temp_WREG      @ 0x1E;
char temp_BSR       @ 0x1F;
char temp_WImage    @ 0x20;
char temp_FSR0      @ 0x21;
char temp_longAC_L  @ 0x22;   // lo byte
char temp_longAC_H  @ 0x23;   // hi byte
char temp_longIX_L  @ 0x24;   // lo byte
char temp_longIX_H  @ 0x25;   // hi byte
char temp_PCLATH    @ 0x26;
#endif

// Working (W) register
registerw WReg;

// Special-purpose registers, Bank 0
#pragma portrw PORTA   @ 0x10;
#pragma portrw DDRB    @ 0x11;
#pragma portrw PORTB   @ 0x12;
#pragma portrw RCSTA @ 0x13; /* receive status and control register */
#define RX9D 0 /* 9th bit of received data (can be parity bit) */
#define OERR 1 /* overrun error bit */
#define FERR 2 /* framing error bit */
#define CREN 4 /* continuous receive enable bit */
#define SREN 5 /* single receive enable bit */
#define RX9  6 /* 9-bit receive enable bit */
#define SPEN 7 /* serial port enable bit */
#pragma portrw RCREG   @ 0x14;
#pragma portrw TXSTA @ 0x15; /* transmit status and control register */
#define TX9D 0 /* 9th bit of transmit data (can be parity) */
#define TRMT 1 /* transmit shift register status bit */
#define SYNC 4 /* USART mode select bit */
#define TXEN 5 /* transmit enable bit */
#define TX9  6 /* 9-bit transmit enable */
#define CSRC 7 /* clock source select bit */
#pragma portrw TXREG   @ 0x16;
#pragma portrw SPBRG   @ 0x17;


// Special-purose registers, Bank 1
#pragma portrw DDRC    @ 0x110;
#pragma portrw PORTC   @ 0x111;
#pragma portrw DDRD    @ 0x112;
#pragma portrw PORTD   @ 0x113;
#pragma portrw DDRE    @ 0x114;
#pragma portrw PORTE   @ 0x115;
#pragma portrw PIR     @ 0x116;
#pragma portrw PIE     @ 0x117;

// Special-purpose registers, Bank 2
#pragma portrw TMR1    @ 0x210;
#pragma portrw TMR2    @ 0x211;
#pragma portrw TMR3L   @ 0x212;
#pragma portrw TMR3H   @ 0x213;
#pragma portrw PR1     @ 0x214;
#pragma portrw PR2     @ 0x215;
#pragma portrw PR3L    @ 0x216;
#define CA1L PR3L
#pragma portrw PR3H    @ 0x217;
#define CA1H PR3H

// Special-purpose registers, Bank 3
#pragma portrw PW1DCL  @ 0x310;
#pragma portrw PW2DCL  @ 0x311;
#pragma portrw PW1DCH  @ 0x312;
#pragma portrw PW2DCH  @ 0x313;
#pragma portrw CA2L    @ 0x314;
#pragma portrw CA2H    @ 0x315;
#pragma portrw TCON1   @ 0x316;
#pragma portrw TCON2   @ 0x317;

// ALUSTA register bits
#define C       0
#define DC      1
#define Z       2
#define OV      3
#define FS0     4
#define FS1     5
#define FS2     6
#define FS3     7

// T0STA register bits
#define   PS0   1
#define   PS1   2
#define   PS2   3
#define   PS3   4
#define RTPS0   1    // For compatibility
#define RTPS1   2    // For..
#define RTPS2   3    // For..
#define RTPS3   4    // For..
#define T0CS    5
#define RTEDG   6
#define T0EDG   6    // For..
#define INTEDG  7

// CPUSTA register bits
#define PD_     2
#define TO_     3
#define GLINTD  4
#define STKAV   5

// INTSTA register bits
#define INTIE   0
#define T0IE    1
#define T0CKIE  2
#define RTXIE   2    // For ..
#define PEIE    3
#define INTIF   4
#define INTIR   4    // For ..
#define T0IF    5
#define T0IR    5    // For...
#define T0CKIF  6
#define  RTXIR  6    // For compatibility
#define PEIF    7
#define PEIR    7    // For compatibility

// PORTA register bits (special pins only)
#define INT     0
#define T0CKI   1
#define RBPU_   7
#define PUEB_   7  // For..

// PORTB register bits (special pins only)
#define CAP1    0
#define CAP2    1
#define PWM1    2
#define PWM2    3
#define TCLK12  4
#define TCLK3   5

// PORTE register bits (special pins only)
#define ALE     0
#define OE_     1
#define WR_     2

// PIR register bits
#define RCIF    0
#define RBFL    0    // For ..
#define TBMT    1    // For ..
#define TXIF    1
#define CA1IR   2
#define CA1IF   2
#define CA2IR   3    // For ..
#define CA2IF   3
#define TM1IR   4    // For ..
#define TMR1IF  4
#define TMR2IF  5
#define TM2IR   5    // For ..
#define TM3IR   6    // For ..
#define TMR3IF  6
#define IRB     7    // For...
#define RBIF    7

// PIE register bits
#define RCIE    0
#define TXIE    1
#define CA1IE   2
#define CA2IE   3
#define TMR1IE  4
#define TM1IE   4    // For ..
#define TMR2IE  5
#define TM2IE   5    // For ..
#define TMR3IE  6
#define TM3IE   6    // For ..
#define RBIE    7
#define IEB     7    // For ..

// PW2DCL (special pin only)
#define TM2PW2  5

// TCON1 register bits
#define TMR1CS  0
#define TMR2CS  1
#define TMR3CS  2
#define TMR1C   0   // For..
#define TMR2C   1   // For..
#define TMR3C   2   // For..
#define T16     3
#define T168_   3   // For..
#define CA1ED0  4
#define CA1ED1  5
#define CA2ED0  6
#define CA2ED1  7

// TCON2 register bits
#define TMR1ON  0
#define TMR2ON  1
#define TMR3ON  2
#define CA1     3
#define PR3_    3
#define PWM1ON  4
#define PWM2ON  5
#define CA1OVF  6
#define CA2OVF  7

/* RETFIE macro  */
#define __RETFIE() #asm ( retfie)

#ifdef NOLONG        
  #asm 
      MACRO PUSH
        MOVFP  ALUSTA , temp_ALUSTA  ; Flags saved
        MOVFP  __WImage,temp_WImage  
        MOVFP  WREG, temp_WREG
        MOVFP  BSR, temp_BSR
        MOVFP  FSR0, temp_FSR0
      ENDM
      
      MACRO POP
        MOVFP  temp_FSR0, FSR0
        MOVFP  temp_BSR,  BSR
        MOVFP  temp_WREG, WREG
        MOVFP  temp_WImage, __WImage
        MOVFP  temp_ALUSTA, ALUSTA  ; Restore flags
      ENDM
  #endasm
#else
  #asm 
      MACRO PUSH
        MOVFP  ALUSTA , temp_ALUSTA  ; Flags saved
        MOVPF  __WImage,temp_WImage
        MOVPF  WREG, temp_WREG
        MOVPF  BSR, temp_BSR
        MOVPF  FSR0, temp_FSR0
        MOVPF  __longAC_L, temp_longAC_L
        MOVPF  __longAC_H, temp_longAC_H
        MOVPF  __longIX_L, temp_longIX_L
        MOVPF  __longIX_H, temp_longIX_H
      ENDM
      
      MACRO POP
        MOVFP  temp_longIX_H, __longIX_H
        MOVFP  temp_longIX_L, __longIX_L
        MOVFP  temp_longAC_H, __longAC_H
        MOVFP  temp_longAC_L, __longAC_L
        MOVFP  temp_FSR0, FSR0
        MOVFP  temp_BSR,  BSR
        MOVFP  temp_WREG, WREG
        MOVFP  temp_WImage, __WImage
        MOVFP  temp_ALUSTA, ALUSTA  ; Restore flags
      ENDM
  #endasm
#endif

/*
        SaveContext will save compiler variables, CPU context
        registers and also setup memory management for entering
        interrupt handling routines
*/
#define SaveContext() #asm " PUSH"

/*
        RestoreContext restores compiler variables, CPU context
        and memory management registers for returning from 
        interrupt handling routines
*/
#define RestoreContext() #asm " POP"

#endif
