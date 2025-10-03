#ifndef __16F874_H
#define __16F874_H
/*
 * MPC Code Development System
 * Header file for Microchip PIC16F874
 *      16F874.H
 * These code may be adapted for any purpose when
 * used with the MPC Code Development system.  No
 * warranty is implied or given as to their usability
 * for any purpose.
 *
 * (c) Copyright 1999   Byte Craft Limited
 * 421 King St.N., Waterloo, ON, Canada, N2J 4E4
 *
 * Nadji Abd-El-Kerim Gali-Ngothe
 *
 * V1.00 NAG 02/99 Initial Version
 * V1.01 AL  10/99 Fixed __longAC_L location
 * V1.02 AL  10/99 Fixed BOR_ definition
 * V1.03 AL  10/99 Removed bit definitions for CMCON,EEINTF,VRCON
 * V1.04 AL  10/99 Modified context saving at 0x0004 and POP macros
 *                 now using 'clrf STATUS' instead of bcf STATUS,RPx
 * V1.05 AL  10/99 Named RAM banks
 * V1.06 AL  10/99 Fixed ADCON0 location
 * V1.07 AL  11/99 Modified to support RAM aliases
 * V1.08 AL  12/99 Modified TXSTA and RCSTA bit field names
 * V1.09 AL  03/00 Added support of ICD (In Circuit Debugger)
 * V1.10 AL  03/00 Fixed '#pragma has' directive
 * V1.11 AL  08/00 Fixed long PUSH macro
 * V1.12 WB  10/00 Added TRISD TRISE
 */

/* Processor core */
#pragma has PIC14;
#pragma has PIC16F874;

/* Reset and interrupt vectors */
#ifndef __ICD__
#pragma vector __RESET @ 0x0000;
#else /* __ICD__ */
#pragma vector __RESET @ 0x0001;
#endif /* __ICD__ */
#pragma vector __INT   @ 0x000B;

/* Data Memory */
#ifndef __ICD__
#define MAXB0   0x80
#else /* __ICD__ */
#define MAXB0   0x70
#pragma memory RAM [0x10-1] @ 0x70+1; /* reserve 0x70 for ICD */
#endif /* __ICD__ */
#define MAXB1   0x100
#ifdef NOLONG  /* no 16 bit variables used */
#pragma memory RAM bank0 [MAXB0 - 0x28] @ 0x28,0x128;
#else
#pragma memory RAM bank0 [MAXB0 - 0x30] @ 0x30,0x130;
#endif
#pragma memory RAM bank1 [MAXB1 - 0xA1] @ 0xA1,0x1A1;

char temp_WREG     @ 0x20,0x120;
char __WImage      @ 0x21,0x121;
char temp_WImage   @ 0x22,0x122;
char temp_STATUS   @ 0x23,0x123;
char temp_PCLATH   @ 0x24,0x124;
char temp_FSR      @ 0x25,0x125;
char __FSRImage    @ 0x26,0x126;
char temp_FSRImage @ 0x27,0x127;

#ifndef NOLONG
  long __longAC      @  0x28,0x128;
  char __longAC_L    @  0x28,0x128;
  char __longAC_H    @  0x29,0x129;
  long __longIX      @  0x2A,0x12A;
  char __longIX_L    @  0x2A,0x12A;
  char __longIX_H    @  0x2B,0x12B;
  char temp_longAC_L @  0x2C,0x12C;
  char temp_longAC_H @  0x2D,0x12D;
  char temp_longIX_L @  0x2E,0x12E;
  char temp_longIX_H @  0x2F,0x12F;
#endif

/* Working (W) register */
registerw  WREG;

/* Special-purpose registers, Bank 0 */
#pragma portrw INDF     @ 0x00,0x80,0x100,0x180;
#pragma portrw TMR0     @ 0x01,0x101;
#pragma portrw PCL      @ 0x02,0x82,0x102,0x182;
#pragma portrw STATUS   @ 0x03,0x83,0x103,0x183;
#pragma portrw FSR      @ 0x04,0x84,0x104,0x184;
#pragma portrw PORTA    @ 0x05;
#pragma portrw PORTB    @ 0x06,0x106;
#pragma portrw PORTC    @ 0x07;
#pragma portrw PORTD    @ 0x08;
#pragma portrw PORTE    @ 0x09;
#pragma portrw PCLATH   @ 0x0A,0x8A,0x10A,0x18A;
#pragma portrw INTCON   @ 0x0B,0x8B,0x10B,0x18B;
#pragma portrw PIR1     @ 0x0C;
#pragma portrw PIR2     @ 0x0D;
#pragma portrw TMR1L    @ 0x0E;
#pragma portrw TMR1H    @ 0x0F;
#pragma portrw T1CON    @ 0x10;
#pragma portrw TMR2     @ 0x11;
#pragma portrw T2CON    @ 0x12;
#pragma portrw SSPBUF   @ 0x13;
#pragma portrw SSPCON   @ 0x14;
#pragma portrw CCPR1L   @ 0x15;
#pragma portrw CCPR1H   @ 0x16;
#pragma portrw CCP1CON  @ 0x17;
#pragma portrw RCSTA @ 0x18; /* receive status and control register */
#define RX9D 0 /* 9th bit of received data (can be parity bit) */
#define OERR 1 /* overrun error bit */
#define FERR 2 /* framing error bit */
#define CREN 4 /* continuous receive enable bit */
#define SREN 5 /* single receive enable bit */
#define RX9  6 /* 9-bit receive enable bit */
#define SPEN 7 /* serial port enable bit */
#pragma portrw TXREG    @ 0x19;
#pragma portrw RCREG    @ 0x1A;
#pragma portrw CCPR2L   @ 0x1B;
#pragma portrw CCPR2H   @ 0x1C;
#pragma portrw CCP2CON  @ 0x1D;
#pragma portrw ADRESH   @ 0x1E;
#pragma portrw ADCON0   @ 0x1F;

/* Special-purpose registers, Bank 1 */
#pragma portrw OPTION   @ 0x81,0x181;
#pragma portrw TRISA    @ 0x85;
#pragma portrw TRISB    @ 0x86,0x186;
#pragma portrw TRISC    @ 0x87;
#pragma portrw TRISD    @ 0x88;
#pragma portrw TRISE    @ 0x89;
#pragma portrw PIE1     @ 0x8C;
#pragma portrw PIE2     @ 0x8D;
#pragma portrw PCON     @ 0x8E;
#pragma portrw SSPCON2  @ 0x91;
#pragma portrw PR2      @ 0x92;
#pragma portrw SSPADD   @ 0x93;
#pragma portrw SSPSTAT  @ 0x94;
#pragma portrw TXSTA @ 0x98; /* transmit status and control register */
#define TX9D 0 /* 9th bit of transmit data (can be parity) */
#define TRMT 1 /* transmit shift register status bit */
#define BRGH 2 /* high baud rate select bit */
#define SYNC 4 /* USART mode select bit */
#define TXEN 5 /* transmit enable bit */
#define TX9  6 /* 9-bit transmit enable */
#define CSRC 7 /* clock source select bit */
#pragma portrw SPBRG    @ 0x99;
#pragma portrw ADRESL   @ 0x9E;
#pragma portrw ADCON1   @ 0x9F;

/* Special-purpose registers, Bank2 */
#pragma portrw EEDATA   @ 0x10C;
#pragma portrw EEADR    @ 0x10D;
#pragma portrw EEDATH   @ 0x10E;
#pragma portrw EEADRH   @ 0x10F;

/* Special-purpose registers, Bank3 */
#pragma portrw EECON1   @ 0x18C;
#pragma portrw EECON2   @ 0x18D;

/* STATUS register bits */
#define C      0
#define DC     1
#define Z      2
#define PD_    3
#define TO_    4
#define RP0    5
#define RP1    6
#define IRP    7

/* INTCON register bits */
#define RBIF   0
#define INTF   1
#define T0IF   2
#define RBIE   3
#define INTE   4
#define T0IE   5
#define PEIE   6
#define GIE    7


/* PIR1 register bit */
#define TMR1IF  0
#define TMR2IF  1
#define CCP1F   2
#define SSPIF   3
#define TXIF    4
#define RCIF    5
#define ADIF    6
#define PSPIF   7

/* PIR2 register bits */
#define CCP2IF  0
#define BCLIF   3
#define EEIF    4

/* T1CON register bits */
#define TMR1ON  0
#define TMR1CS  1
#define T1SYNC_ 2
#define T1OSCEN 3 
#define T1CKPS0 4
#define T1CKPS1 5

/* T2CON register bits */
#define T2CKPS0 0
#define T2CKPS1 1
#define TMR2ON  2
#define TOUTPS0 3
#define TOUTPS1 4
#define TOUTPS2 5
#define TOUTPS3 6

/* SSPCON regiser bits */
#define SSPM0   0
#define SSPM1   1
#define SSPM2   2
#define SSPM3   3
#define CKP     4
#define SSPEN   5
#define SSPOV   6
#define WCOL    7

/* CCP2CON register bits */
#define CCP2M0  0
#define CCP2M1  1
#define CCP2M2  2
#define CCP2M3  3
#define CCP2Y   4
#define CCP2X   5

/* ADCON0 register bits */
#define ADON    0
#define GO      2
#define DONE_   2
#define CHS0    3
#define CHS1    4
#define CHS2    5
#define ADCS0   6
#define ADCS1   7

/* PIE1 register bits */
#define TMR1IE  0
#define TMR2IE  1
#define CCP1IE  2
#define SSPIE   3
#define TXIE    4
#define RCIE    5
#define ADIE    6
#define PSPIE   7

/* PIE2 register bits */
#define CCP2IE  0
#define BCLIE   3
#define EEIE    4

/* SSPCON2 register bits */
#define SEN     0
#define RSEN    1
#define PEN     2
#define RCEN    3
#define ACKEN   4
#define ACKDT   5
#define ACKSTAT 6
#define GCEN    7

/* SSPSTAT register bits */
#define BF      0
#define UA      1
#define R       2
#define W_      2
#define S       3
#define P       4
#define D       5
#define A_      5
#define CKE     6
#define SMP     7

/* ADCON1 register bits */
#define PCFG0   0
#define PCFG1   1
#define PCFG2   2
#define PCFG3   3
#define ADFM    7

/* EECON1 register bits */
#define RD      0
#define WR      1
#define WREN    2
#define WRERR   3
#define EEPGD   7

/* PORTA register bits (special pins only) */
#define RA0     0
#define RA1     1
#define RA2     2
#define RA3     3
#define RA4     4

/* PORTB register bits (special pins only) */
#define RB0     0
#define RB1     1
#define RB2     2
#define RB3     3
#define RB4     4
#define RB5     5
#define RB6     6
#define RB7     7

/* PORTE register bits */
#define RE0     0
#define RE1     1
#define RE2     2

/* OPTION register bits */
#define PS0    0
#define PS1    1
#define PS2    2
#define PSA    3
#define T0SE   4
#define T0CS   5
#define INTEDG 6
#define RBPU_  7

/* TRISA register bits */
#define TRISA0  0
#define TRISA1  1
#define TRISA2  2
#define TRISA3  3
#define TRISA4  4

/* TRISB register bits */
#define TRISB0  0
#define TRISB1  1
#define TRISB2  2
#define TRISB3  3
#define TRISB4  4
#define TRISB5  5
#define TRISB6  6
#define TRISB7  7

/* PCON register bits */
#define BOR_ 0
#define POR_ 1

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

#asm 
        org 4
        movwf temp_WREG       ; goes to 0x20 or 0xA0  0004h
        swapf STATUS,W        ;                       0005h
        clrf  STATUS          ;                       0006h
        movwf temp_STATUS     ; Save STATUS           0007h
        movf  PCLATH,W        ;                       0008h
        movwf temp_PCLATH     ; Save PCLATH           0009h
        clrf  PCLATH          ; Clear PCLATH          000Ah
#endasm
       
/* ROM size/starting address */

#ifdef __ICD__
#define MAXROM 0x1000-256 /* Total program memory space ( 4K bytes) */
#define ROM_SIZE 0x1000-256 /* Total program memory space ( 4K bytes) */
#else /* __ICD__ */
#define MAXROM 0x1000 /* Total program memory space ( 4K bytes) */
#define ROM_SIZE 0x1000 /* Total program memory space ( 4K bytes) */
#endif /* __ICD__ */
#define ROMSTART 0x0D /* Beginning of ROM */

#pragma memory ROM [MAXROM - ROMSTART ] @ ROMSTART;

#ifdef NOLONG
  #asm
    MACRO PUSH
        movf  __WImage,W      ;
        movwf temp_WImage     ; Save __WImage
        movf  FSR, W          ;
        movwf temp_FSR        ;Save FSR
        movf  __FSRImage,W    ;
        movwf temp_FSRImage   ;Save __FSRImage
    ENDM
  #endasm
#else
  #asm  
    MACRO PUSH
        movf  __WImage,W     ;
        movwf temp_WImage    ; Save __Image
        movf  FSR,W          ;
        movwf temp_FSR       ; Save FSR
        movf  __FSRImage,W   ;
        movwf temp_FSRImage  ; Save __FSRImage
        movf  __longAC_L,W   ;
        movwf temp_longAC_L  ;
        movf  __longAC_H,W   ;
        movwf temp_longAC_H  ;
        movf  __longIX_L,W   ;
        movwf temp_longIX_L  ;
        movf  __longIX_H,W   ;
        movwf temp_longIX_H  ;
     ENDM
#endasm
#endif

#ifdef NOLONG
  #asm
    MACRO POP
        CLRF  STATUS
        MOVF  temp_FSRImage,W
        MOVWF __FSRImage
        MOVF  temp_PCLATH,W
        MOVWF PCLATH
        MOVF  temp_WImage,W
        MOVWF __WImage
        MOVF  temp_FSR,W
        MOVWF FSR
        SWAPF temp_STATUS,W
        MOVWF STATUS         ;RP0,RP1 and IRP restored
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W    ;W restored
    ENDM
  #endasm
#else
  #asm
    MACRO POP
        CLRF  STATUS
        MOVF  temp_longIX_H,W
        MOVWF __longIX_H
        MOVF  temp_longIX_L,W
        MOVWF __longIX_L
        MOVF  temp_longAC_H,W
        MOVWF __longAC_H
        MOVF  temp_longAC_L,W
        MOVWF __longAC_L
        MOVF  temp_FSRImage,W
        MOVWF __FSRImage
        MOVF  temp_WImage,W
        MOVWF __WImage
        MOVF  temp_PCLATH,W
        MOVWF PCLATH
        MOVF  temp_FSR,W
        MOVWF FSR
        SWAPF temp_STATUS,W
        MOVWF STATUS         ;RP0,RP1 and IRP restored
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W    ;W restored
    ENDM
  #endasm
#endif

#define RestoreContext()  #asm " POP"
#define SaveContext()     #asm " PUSH"

#ifdef __ICD__
#pragma __CONFIG @ 0x0000 = 0; /* put a NOP at 0x0000 */
#endif /* __ICD__ */

#endif
