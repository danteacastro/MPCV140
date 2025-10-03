#ifndef __17C766_H
#define __17C766_H
/*      MPC Code Development System
 *      Header file for PIC17C766
 *              17C766.H
 *      These code may be adapted for any purpose when
 *      used with the MPC Code Development system.  No
 *      warranty is implied or given as to their usability
 *      for any purpose.
 *      
 *      (c) Copyright 1997 Byte Craft Limited
 *      421 King St.N., Waterloo, ON, Canada, N2J 4E4
 *      Bruno Bratti
 *      REVISION HISTORY:
 *
 * V1.04  AL   21/01/98
 * Fixed SaveContext: now saves ALUSTA before any MOVPF
 * V1.05  AL   22/01/98
 * Fixed RestoreContext: now clears the BSR before restoring
 * V1.09  AL   04/05/98
 * Simplified Save/RestoreContext: ISR's must be before 0x2000
 * V1.10  AL   02/06/98
 * Fixed simplified Save/RestoreContext and moved ISR temp variables
 * V1.11  AL   19/06/98 save PCLATH before ISR goto
 * V1.12  AL 08/12/99
 * Modified TXSTA and RCSTA bit field names
 */

/*Processor core*/
#pragma has PIC16;

/*Processor type*/
#pragma has PIC17C766;

/*Multiply*/
#pragma has MUL;

/*Interrupt vectors*/

#define RESET_VECTOR 0x0000
#define INT_VECTOR   0x0008
#define TMR0_VECTOR  0x0010
#define RTCC_VECTOR  0x0010
#define RTpin_VECTOR 0x0018
#define PIV_VECTOR   0x0020

/*Program Memory*/
#define CODE_START 0x22
#define MAXROM 0x4000   /*16K  words of program memory*/
#pragma memory ROM [MAXROM - CODE_START] @ CODE_START;

/*Data Memory*/
#ifdef NOLONG  /*no 16 bit variables used*/
/*      bank0 goes from 0x1A to 0xFF
 *      2 bytes of unbanked ram and 5 bytes of banked ram
 *      are reserved for the compiler */
#define B0START 0x1A+2
#define B0SIZE 0x100-B0START-5
#else   /* Normal case */
/*      bank0 goes from 0x1A to 0xFF
 *      all 6 bytes of unbanked ram and 9 bytes of banked ram
 *      are reserved for the compiler */
#define B0START 0x1A+6
#define B0SIZE 0x100-B0START-9
#endif /* NOLONG */

#define B1START 0x120
#define B2START 0x220
#define B3START 0x320
#define B1SIZE 0x200-B1START
#define B2SIZE 0x300-B2START
#define B3SIZE 0x400-B3START

#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;
#pragma memory RAM bank2 [B2SIZE] @ B2START;
#pragma memory RAM bank3 [B3SIZE] @ B3START;

/* BANK0 U=unbanked B=banked
 * 0x1A                        0xFF
 * |                           |
 * |   0x20                    |
 * |   |                       |
 * v   v                       v
 * |UUUUBBBBBBBBBBBBBBBBBBBBBBBBB|
 * |<>-----------------------<-->|
 *  ^-- temp_PCLATH          ^-- temp_WImage
 *   __WImage                 temp_ALUSTA
 *   __longIX (2 bytes)       temp_FSR0
 *   __longAC (2 bytes)       temp_BSR
 *   temp_WREG
 *   temp_longIX (2 bytes)
 *   temp_longAC (2 bytes) */

/*Special-purpose registers, Unbanked*/
#pragma portrw INDF0   @ 0x00;
#pragma portrw FSR0    @ 0x01;
#pragma portrw PCL     @ 0x02;
#pragma portrw PCLATH  @ 0x03;
#pragma portrw ALUSTA  @ 0x04;
#pragma portrw T0STA   @ 0x05;
#define RTCSTA T0STA           /*For compatibility*/
#pragma portrw CPUSTA  @ 0x06;
#pragma portrw INTSTA  @ 0x07;
#pragma portrw INDF1   @ 0x08;
#pragma portrw FSR1    @ 0x09;
#pragma portrw WREG    @ 0x0A;
#pragma portrw TMR0L   @ 0x0B;
#define RTCCL  TMR0L           /*For compatibility*/
#pragma portrw TMR0H   @ 0x0C;
#define RTCCH  TMR0H           /*For compatibility*/
#pragma portrw TBLPTRL @ 0x0D;
#pragma portrw TBLPTRH @ 0x0E;
#pragma portrw BSR     @ 0x0F;

#pragma portrw PRODL   @ 0x18;
#pragma portrw PRODH   @ 0x19;

#ifdef NOLONG  /*No __longAc, __longIX or their temps.*/
char temp_PCLATH    @ 0x1A; /* temp_PCLATH must be in unbanked RAM */
char __WImage       @ 0x1B; /*__WImage, for internal use by MPC*/

char temp_WImage    @ 0xFB;
char temp_ALUSTA    @ 0xFC;
char temp_FSR0      @ 0xFD;
char temp_BSR       @ 0xFE;
char temp_WREG      @ 0xFF;

#else /*NOLONG*/
long __longAC       @ 0x1A;   /*Used in long calculations*/
char __longAC_L     @ 0x1A;   /*lo byte*/
char __longAC_H     @ 0x1B;   /*hi byte*/
char __WImage       @ 0x1C;   /*Pseudo accumulator*/
long __longIX       @ 0x1D;   /*Pseudo index register*/
char __longIX_L     @ 0x1D;   /*lo byte*/
char __longIX_H     @ 0x1E;   /*hi byte*/

/*Temporary variables for saving context*/
char temp_PCLATH    @ 0x1F; /* temp_PCLATH must be in unbanked RAM */

char temp_WREG      @ 0xF7;
char temp_ALUSTA    @ 0xF8;   /*MOVFP*/
char temp_WImage    @ 0xF9;
char temp_FSR0      @ 0xFA;
char temp_longAC_L  @ 0xFB;   /*lo byte*/
char temp_longAC_H  @ 0xFC;   /*hi byte*/
char temp_longIX_L  @ 0xFD;   /*lo byte*/
char temp_longIX_H  @ 0xFE;   /*hi byte*/
char temp_BSR       @ 0xFF;

#endif /*NOLONG*/

/*Working (W) register*/

registerw WReg;

/*Special-purpose registers, Bank 0*/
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
#pragma portrw RCSTA1  @ 0x13;  /*aka*/
#pragma portrw RCREG   @ 0x14;
#pragma portrw RCREG1  @ 0x14;  /*aka*/
#pragma portrw TXSTA @ 0x15; /* transmit status and control register */
#define TX9D 0 /* 9th bit of transmit data (can be parity) */
#define TRMT 1 /* transmit shift register status bit */
#define SYNC 4 /* USART mode select bit */
#define TXEN 5 /* transmit enable bit */
#define TX9  6 /* 9-bit transmit enable */
#define CSRC 7 /* clock source select bit */
#pragma portrw TXSTA1  @ 0x15;  /*aka*/
#pragma portrw TXREG   @ 0x16;
#pragma portrw TXREG1  @ 0x16;  /*aka*/
#pragma portrw SPBRG   @ 0x17;
#pragma portrw SPBRG1  @ 0x17;  /*aka*/



/*Special-purose registers, Bank 1*/
#pragma portrw DDRC    @ 0x110;
#pragma portrw PORTC   @ 0x111;
#pragma portrw DDRD    @ 0x112;
#pragma portrw PORTD   @ 0x113;
#pragma portrw DDRE    @ 0x114;
#pragma portrw PORTE   @ 0x115;
#pragma portrw PIR     @ 0x116;
#pragma portrw PIR1    @ 0x116; /*aka*/
#pragma portrw PIE     @ 0x117;
#pragma portrw PIE1    @ 0x117; /*aka*/

/*Special-purpose registers, Bank 2*/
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

/*Special-purpose registers, Bank 3*/
#pragma portrw PW1DCL  @ 0x310;
#pragma portrw PW2DCL  @ 0x311;
#pragma portrw PW1DCH  @ 0x312;
#pragma portrw PW2DCH  @ 0x313;
#pragma portrw CA2L    @ 0x314;
#pragma portrw CA2H    @ 0x315;
#pragma portrw TCON1   @ 0x316;
#pragma portrw TCON2   @ 0x317;

/*Special-purpose registers, Bank 4*/
#pragma portrw PIR2 @ 0x410;
#pragma portrw PIE2 @ 0x411;
#pragma portrw RCSTA2 @ 0x413;
#pragma portrw RCREG2 @ 0x414;
#pragma portrw TXSTA2 @ 0x415;
#pragma portrw TXREG2 @ 0x416;
#pragma portrw SPBRG2 @ 0x0417;

/*Special-purpose registers, Bank 5*/
#pragma portrw DDRF @ 0x510;
#pragma portrw PORTF @ 0x511;
#pragma portrw DDRG @ 0x512;
#pragma portrw PORTG @ 0x513;
#pragma portrw ADCON0 @ 0x514;
#pragma portrw ADCON1 @ 0x515;
#pragma portrw ADRESL @ 0x516;
#pragma portrw ADRESH @ 0x517;

/*Special-purpose registers, Bank 6*/
#pragma portrw SSPADD @ 0x610;
#pragma portrw SSPCON1 @ 0x611;
#pragma portrw SSPCON2 @ 0x612;
#pragma portrw SSPSTAT @ 0x613;
#pragma portrw SSPBUF @ 0x614;

/*Special-purpose registers, Bank 7*/
#pragma portrw PW3DCL @ 0x710;
#pragma portrw PW3DCH @ 0x711;
#pragma portrw CA3L @ 0x712;
#pragma portrw CH @ 0x713;
#pragma portrw CA4L @ 0x714;
#pragma portrw CA4H @ 0x715;
#pragma portrw TCON3 @ 0x716;

/*Special-purpose retgisters, Bank 8*/
#pragma portrw DDRH     @ 0x810;
#pragma portrw PORTH    @ 0x811;
#pragma portrw DDRJ     @ 0x812;
#pragma portrw PORTJ    @ 0x813;

/*ALUSTA register bits*/
#define C       0
#define DC      1
#define Z       2
#define OV      3
#define FS0     4
#define FS1     5
#define FS2     6
#define FS3     7

/*T0STA register bits*/ 
#define   PS0   1
#define   PS1   2
#define   PS2   3
#define   PS3   4
#define RTPS0   1    /*For compatibility*/
#define TOPS0   1    /* New */   
#define RTPS1   2    /*For compatibility*/
#define TOPS1   2    /* New */
#define RTPS2   3    /*For compatibility*/
#define TOPS2   3    /* New */ 
#define RTPS3   4    /*For compatibility*/
#define TOPS3   4    /* New */
#define T0CS    5
#define RTEDG   6
#define T0EDG   6    /*For compatibility*/
#define TOSE    6    /* New */ 
#define INTEDG  7

/*CPUSTA register bits*/
#define BOR_    0      //
#define POR_    1      //
#define PD_     2      // 
#define TO_     3
#define GLINTD  4
#define STKAV   5

/*INTSTA register bits*/
#define INTIE   0
#define T0IE    1
#define T0CKIE  2
#define RTXIE   2    /*For compatibility*/
#define PEIE    3
#define INTIF   4
#define INTIR   4    /*For compatibility*/
#define T0IF    5
#define T0IR    5    /*For compatibility*/
#define T0CKIF  6
#define  RTXIR  6    /*For compatibility*/
#define PEIF    7
#define PEIR    7    /*For compatibility*/

/*PORTA register bits (special pins only)*/
#define INT     0       //
#define RA0     0       //
#define T0CKI   1       //
#define RA1     1       //
#define RA2     2       //
#define SS_     2       //
#define SCL     2       //
#define RA3     3       //
#define SDI     3       //
#define SDA     3       //
#define RA4     4       //
#define RX1     4       //
#define DT1     4       //
#define RA5     5       //
#define TX1     5       //
#define CK1     5       //
#define RBPU_   7
#define PUEB_   7  /*For compatibility*/

/*PORTB register bits (special pins only)*/
#define CAP1    0
#define RB0     0       //
#define CAP2    1
#define RB1     1       //
#define PWM1    2
#define RB2     2       //
#define PWM2    3
#define RB3     3       //
#define TCLK12  4
#define RB4     4       //
#define TCLK3   5
#define RB5     5       //
#define SCK     6       //
#define RB6     6       //
#define SDO     7       //
#define RB7     2       //

/*TXSTA1 register bits*/
#define TX9D    0       //
#define TXD8    0       // for backward compatibility
#define TRMT    1
#define SYNC    4
#define TXEN    5
#define TX89    6       // for bacward compatibility
#define TX9     6       //
#define CSRC    7

/*PORTC register bits */   //
#define RC0     0       
#define AD0     0
#define RC1     1
#define AD1     1
#define RC2     2
#define AD2     2
#define RC3     3
#define AD3     3
#define RC4     4
#define AD4     4
#define RC5     5
#define AD5     5
#define RC6     6
#define AD6     6
#define RC7     7
#define AD7     7

/* PORTD register bits */
#define RD0     0
#define AD8     0
#define RD1     1
#define AD9     1
#define RD2     2
#define AD10    2
#define RD3     3
#define AD11    3
#define RD4     4
#define AD12    4
#define RD5     5
#define AD13    5
#define RD6     6
#define AD14    6
#define RD7     7
#define AD15    7

/*PORTE register bits (special pins only)*/
#define ALE     0
#define RE0     0
#define OE_     1
#define RE1     1
#define RE2     2
#define WR_     2
#define RE3     3
#define CAP4    4

/*PIR1 register bits*/
#define RCIF    0
#define RC1IF   0    /*For compatibility*/
#define RBFL    0    /*For compatibility*/
#define TBMT    1    /*For compatibility*/
#define TXIF    1
#define TX1IF   1    /*For compatibility*/
#define CA1IR   2
#define CA1IF   2
#define CA2IR   3    /*For compatibility*/
#define CA2IF   3
#define TM1IR   4    /*For compatibility*/
#define TMR1IF  4
#define TMR2IF  5
#define TM2IR   5    /*For compatibility*/
#define TM3IR   6    /*For compatibility*/
#define TMR3IF  6
#define IRB     7    /*For compatibility*/
#define RBIF    7

/*PIE register bits*/
#define RCIE    0
#define RC1IE   0       /*aka*/
#define TXIE    1
#define TX1IE   1       /*aka*/
#define CA1IE   2
#define CA2IE   3
#define TMR1IE  4
#define TM1IE   4   /*For compatibility*/
#define TMR2IE  5
#define TM2IE   5   /*For compatibility*/
#define TMR3IE  6
#define TM3IE   6   /*For compatibility*/
#define RBIE    7
#define IEB     7    /*For compatibility*/

/*PW1DCL register bits*/
#define DC0     6
#define DC1     7

/*PW2DCL (special pin only)*/
#define TM2PW2  5

/*PW1DCH and PW2DCH register bits*/
#define DC2     0
#define DC3     1
#define DC4     2
#define DC5     3
#define DC6     4
#define DC7     5
#define DC8     6
#define DC9     7

/*TCON1 register bits*/
#define TMR1CS  0
#define TMR2CS  1
#define TMR3CS  2
#define TMR1C   0   /*For compatibility*/
#define TMR2C   1   /*For compatibility*/
#define TMR3C   2   /*For compatibility*/
#define T16     3
#define T168_   3   /*For compatibility*/
#define CA1ED0   4
#define CA1ED1  5
#define CA2ED0  6
#define CA2ED1  7

/*TCON2 register bits*/
#define TMR1ON  0
#define TMR2ON  1
#define TMR3ON  2
#define CA1     3
#define PR3_    3
#define PWM1ON  4
#define PWM2ON  5
#define CA1OVF  6
#define CA2OVF  7

/*PIR2 register bits*/
#define SSPIF 7
#define BCLIF 6
#define ADIF 5
#define CAF 3
#define CA3IF 2
#define TX2IF 1
#define RC2IF 0

/*PIE2 register bits*/
#define SSPIE 7
#define BCLIE 6
#define ADIE 5
#define CA4IE 3
#define CA3IE 2
#define TX2IE 1
#define RC2IE 0

/*RCSTA2 register bits*/
#define SPEN 7
#define RX9 6
#define SREN 5
#define CREN 4
#define FERR 2
#define OERR 1
#define RX9D 0

/*TXSTA2 register bits*/
#define CSRC 7
#define TX9  6
#define TXEN 5
#define SYNC 4
#define TRMT 1
#define TX9D 0

/*PORTF register bits*/
#define AN11 7
#define RF7  7
#define AN10 6
#define RF6  6
#define AN9  5
#define RF5  5
#define AN8  4
#define RF4  4
#define AN7  3
#define RF3  3
#define AN6  2
#define RF2  2
#define AN5  1
#define RF1  1
#define AN4  0
#define RF0  0

/*PORTG register bits*/
#define TX2  7
#define CK2  7
#define RG7  7
#define RX2  6
#define DT2  6
#define RG6  6
#define PWM3 5
#define RG5  5
#define CAP3 4
#define RG4  4
#define AN0  3
#define RG3  3
#define AN1  2
#define RG2  2
#define AN2  1
#define RG1  1
#define AN3  0
#define RG0  0

/*ADCON0 register bits*/
#define CHS3 7
#define CHS2 6
#define CHS1 5
#define CHS0 4
#define GO 2
#define DONE_ 2
#define ADON 0

/*ADCON1 register bits*/
#define ADCS1 7
#define ADCS0 6
#define ADFM 5
#define PCFG3 3
#define PCFG2 2
#define PCFG1 1
#define PCFG0 0

/*SSPCON1 register bits*/
#define WCOL 7
#define SSPOV 6
#define SSPEN 5
#define CKP 4
#define SSPM3 3
#define SSPM2 2
#define SSPM1 1
#define SSPM0 0

/*SSPCON2 register bits*/
#define GCEN 7
#define AKSTAT 6
#define ACKSTAT 6
#define AKDT 5
#define ACKDT 5
#define AKEN 4
#define ACKEN 4
#define RCEN 3
#define PEN 2
#define RSEN 1
#define SEN 0

/*SSPSTAT register bits*/
#define SMP 7
#define CKE 6
#define D/A 5
#define A_ 5
#define P 4
#define S 3
#define R/W 2
#define W_ 2
#define UA 1
#define BF 0

/*PW3DCL register bits*/
#define DC1 7
#define DC0 6
#define TM2PW3 5

/*PW3DCH register bits*/
#define DC9 7
#define DC8 6
#define DC7 5
#define DC6 4
#define DC5 3
#define DC4 2
#define DC3 1
#define DC2 0

/*TCON3 register bits*/
#define CA4OVF 6
#define CA3OVF 5
#define CA4ED1 4
#define CA4ED0 3
#define CA3ED1 2
#define CA3ED0 1
#define PWM30N 0

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

#ifdef NOLONG        
#asm 
        MACRO PUSH
                MOVFP BSR,PCLATH 
                CLRF BSR
                MOVPF ALUSTA,temp_ALUSTA
                MOVPF PCLATH,temp_BSR
                MOVPF WREG,temp_WREG
                MOVPF  __WImage,temp_WImage
                MOVPF  FSR0, temp_FSR0
        ENDM
        MACRO POP
                CLRF   BSR
                MOVFP  temp_FSR0, FSR0
                MOVFP  temp_WImage, __WImage
                MOVFP  temp_PCLATH, PCLATH  ; Restore ROM memory management
                MOVFP  temp_ALUSTA, ALUSTA  ; Restore flags
                MOVFP  temp_WREG, WREG
                MOVFP  temp_BSR,  BSR
        ENDM
#endasm
#else
#asm
        MACRO PUSH
                MOVFP BSR,PCLATH
                CLRF BSR ;CLRF does not effect the status register
                MOVPF ALUSTA,temp_ALUSTA ;ALUSTA is read before it is affected
                MOVPF PCLATH,temp_BSR
                MOVPF WREG,temp_WREG
                MOVPF __WImage,temp_WImage
                MOVPF FSR0, temp_FSR0
                MOVPF __longAC_L, temp_longAC_L
                MOVPF __longAC_H, temp_longAC_H
                MOVPF __longIX_L, temp_longIX_L
                MOVPF __longIX_H, temp_longIX_H
        ENDM
        MACRO POP
                CLRF   BSR
                MOVFP temp_longIX_L, __longIX_L
                MOVFP temp_longIX_H, __longIX_H
                MOVFP temp_longAC_L, __longAC_L
                MOVFP temp_longAC_H, __longAC_H
                MOVFP temp_FSR0, FSR0
                MOVFP temp_WImage, __WImage
                MOVFP temp_PCLATH, PCLATH  ; Restore ROM memory management
                MOVFP temp_ALUSTA, ALUSTA  ; Restore flags
                MOVFP temp_WREG, WREG
                MOVFP temp_BSR,  BSR
        ENDM
#endasm
#endif

/* The instructions
 *      movfp PCLATH,temp_PCLATH
 *      goto __<isr routine> /* __<isr routine> must located before 0x2000 */
 * are places at each interrupt vector */
        
#define MOVFP_OP 0x60
#define SAVE_PCLATH_OPH (MOVFP_OP|temp_PCLATH)
#define SAVE_PCLATH_OPL (PCLATH)

#pragma __CONFIG @ INT_VECTOR   = (SAVE_PCLATH_OPH<<8)|SAVE_PCLATH_OPL;
#pragma __CONFIG @ TMR0_VECTOR  = (SAVE_PCLATH_OPH<<8)|SAVE_PCLATH_OPL;
#pragma __CONFIG @ RTpin_VECTOR = (SAVE_PCLATH_OPH<<8)|SAVE_PCLATH_OPL;
#pragma __CONFIG @ PIV_VECTOR   = (SAVE_PCLATH_OPH<<8)|SAVE_PCLATH_OPL;

#pragma vector __RESET @ RESET_VECTOR;
#pragma vector __INT   @ INT_VECTOR+1;
#pragma vector __TMR0  @ TMR0_VECTOR+1;
#pragma vector __RTCC  @ RTCC_VECTOR+1;
#pragma vector __RTpin @ RTpin_VECTOR+1;
#pragma vector __PIV   @ PIV_VECTOR+1;

/* SaveContext will save compiler variables, CPU context
 * registers and also setup memory management for entering
 * interrupt handling routines */

#define SaveContext()     #asm " PUSH"

/* RestoreContext restores compiler variables, CPU context
 * and memory management registers for returning from 
 * interrupt handling routines */

#define RestoreContext()  #asm " POP"

/* The interrupt handling subroutines must be located before 0x2000
 * in order for the SaveContext and RestoreContext to function properly */

#endif
