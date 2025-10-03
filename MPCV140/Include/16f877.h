#ifndef __16F877_H
#define __16F877_H
/*
 * MPC Code Development System
 * Header file for Microchip PIC16F877      
 *      16F877.H
 * These code may be adapted for any purpose when
 * used with the MPC Code Development system.  No
 * warranty is implied or given as to their usability
 * for any purpose.
 *
 * (c) Copyright 1999 Byte Craft Limited
 * 421 King St.N., Waterloo, ON, Canada, N2J 4E4
 *
 * Gali-Ngothe Nadji
 *
 * V1.00 Jan 5, 1999     Creation of this header file.
 * V1.01 Jul 4, 1999     Modified RestoreContext.  Changed BCF STATUS,XX to CLRF
 *                       STATUS
 * V1.02 Jul 4, 1999     Added support of ICD (In Circuit Debugger)
 * V1.03 Jul 4, 1999     Fixed ADCON1 bit definitions
 * V1.04 Nov 12, 1999    Modified to support RAM aliasing
 * V1.05 AL 08/12/99 Modified TXSTA and RCSTA bit field names
 * V1.06 AL  01/00 fixed support for ICD, fixed size of NOBANK
 * V1.07 AL  03/00 Fixed '#pragma has' directive
 */

/* Processor core */
#pragma has PIC14;
#pragma has PIC16F877;

/* Reset and Interrupt vectors */
#ifndef __ICD__
#pragma vector __RESET @ 0x0000;
#else /* __ICD__ */
#pragma vector __RESET @ 0x0001;
#endif /* __ICD__ */
#pragma vector __INT   @ 0x000B;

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
#define B2START 0x110
#define B3START 0x190
#define B0SIZE 0x70-B0START
#define B1SIZE 0xF0-B1START
#define B2SIZE 0x170-B2START
#define B3SIZE 0x1F0-B3START
#ifdef __ICD__
#define NOBANKSTART 0x71,0xF1,0x171,0x1F1
#pragma memory RAM register [NOBANKSIZE-1] @ NOBANKSTART;
#else /* __ICD__ */
#define NOBANKSTART 0x70,0xF0,0x170,0x1F0
#pragma memory RAM register [NOBANKSIZE] @ NOBANKSTART;
#endif /* __ICD__ */

#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;
#pragma memory RAM bank2 [B2SIZE] @ B2START;
#ifndef __ICD__
#pragma memory RAM bank3 [B3SIZE] @ B3START;
#else /* __ICD__ */
/* reserve 0x1EB,0x1EC,0x1ED,0x1EE,0x1EF for ICD */
#pragma memory RAM bank3 [B3SIZE-5] @ B3START;
#endif /* __ICD__ */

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

#ifdef __ICD__
#define ROM_SIZE  0x2000-256 /* Total program memory space ( 8K words) */
#define MAXROM    0x2000-256 /* Total program memory space ( 8K words) */
#else /* __ICD__ */
#define ROM_SIZE  0x2000     /* Total program memory space ( 8K words) */
#define MAXROM    0x2000     /* Total program memory space ( 8K words) */
#endif /* __ICD__ */

char temp_WREG     @ 0x7F,0xFF,0x17F,0x1FF;   
char __WImage      @ 0x7E,0xFE,0x17E,0x1FE; 
char __FSRImage    @ 0x7D,0xFD,0x17D,0x1FD; 

char temp_WImage   @ 0x20; 
char temp_STATUS   @ 0x21; 
char temp_PCLATH   @ 0x22; 
char temp_FSR      @ 0x23; 
char temp_FSRImage @ 0x24; 

#ifndef NOLONG
  long __longAC      @  0x7B,0xFB,0x17B,0x1FB;
  char __longAC_L    @  0x7B,0xFB,0x17B,0x1FB;
  char __longAC_H    @  0x7C,0xFC,0x17C,0x1FC;
  long __longIX      @  0x79,0xF9,0x179,0x1F9;
  char __longIX_L    @  0x79,0xF9,0x179,0x1F9;
  char __longIX_H    @  0x7A,0xFA,0x17A,0x1FA;

  char temp_longAC_L @  0x25; 
  char temp_longAC_H @  0x26; 
  char temp_longIX_L @  0x27; 
  char temp_longIX_H @  0x28; 
#endif

/* Working (W) register */
registerw  WREG;

/* Special-purpose Registers */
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

#pragma portrw EEDATA   @ 0x10C;
#pragma portrw EEADR    @ 0x10D;
#pragma portrw EEDATH   @ 0x10E;
#pragma portrw EEADRH   @ 0x10F;

#pragma portrw EECON1   @ 0x18C;
#pragma portrw EECON2   @ 0x18D;

/* STATUS register bits */
#define C       0
#define DC      1
#define Z       2
#define NOT_PD  3
#define PD_     3
#define NOT_TO  4
#define TO_     4
#define RP0     5
#define RP1     6
#define IRP     7

/* PORTA register bits (only special pins) */
#define AN0     0
#define RA0     0
#define AN1     1
#define RA1     1
#define AN2     2
#define RA2     2
#define AN3     3
#define RA3     3
#define VREF    3
#define T0CKI   4
#define RA4     4
#define RA5     5
#define AN4     5
#define SS_     5

/* PORTB register bits (only special pins) */
#define INT     0
#define RB0     0
#define RB1     1
#define RB2     2
#define RB3     3
#define PGM     3
#define RB4     4
#define RB5     5
#define RB6     6
#define PGC     6
#define RB7     7
#define PGD     7

/* PORTC register bits (only special pins) */
#define T1CKI   0
#define T1OS0   0
#define RC0     0
#define T1OS1   1
#define CCP2    1
#define RC1     1
#define CCP1    2
#define RC2     2
#define SCK     3
#define SCL     3
#define RC3     3
#define SDI     4
#define SDA     4
#define RC4     4
#define SDO     5
#define RC5     5
#define TX      6
#define CK      6
#define RC6     6
#define RX      7
#define DT      7
#define RC7     7

/* PORTD register bits */
#define RD0     0
#define PSP0    0
#define RD1     1
#define PSP1    1
#define RD2     2
#define PSP2    2
#define RD3     3
#define PSP3    3
#define RD4     4
#define PSP4    4
#define RD5     5
#define PSP5    5
#define RD6     6
#define PSP6    6
#define RD7     7
#define PSP7    7

/* PORTE register bits */
#define RE0     0
#define RD_     0
#define AN5     0
#define RE1     1
#define WR_     1
#define AN6     1
#define RE2     2
#define CS_     2
#define AN7     2

/* TRISE register bits */
#define Bit0    0
#define Bit1    1
#define Bit2    2
#define PSPMODE 4
#define IBOV    5
#define OBF     6
#define IBF     7

/* EECON1 register bits */
#define EERD    0
#define EEWR    1
#define WREN    2
#define WRERR   3
#define EEPGD   7

/* INTCON register bits */
#define RBIF    0
#define INTF    1
#define T0IF    2
#define RBIE    3
#define INTE    4
#define T0IE    5
#define PEIE    6
#define GIE     7

/* PIR1 register bits */
#define TMR1IF  0
#define TMR2IF  1
#define CCP1IF  2
#define SSPIF   3
#define TXIF    4
#define RCIF    5
#define RXIF    5 /* old name */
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

/* SSPCON register bits */
#define SSPM0   0
#define SSPM1   1
#define SSPM2   2
#define SSPM3   3
#define CKP     4
#define SSPEN   5
#define SSPOV   6
#define WCOL    7

/* SSPCON2 register bits */
#define SEN     0
#define RSEN    1
#define PEN     2
#define RCEN    3
#define ACKEN   4
#define ACKDT   5
#define ACKSTAT 6
#define GCEN    7

/* CCP1CON Bits   -> (d)(d) */
#define CCP1M0  0
#define CCP1M1  1
#define CCP1M2  2
#define CCP1M3  3
#define CCP1Y   4
#define CCP1X   5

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

/* OPTION register bits */
#define PS0     0
#define PS1     1
#define PS2     2
#define PSA     3
#define T0SE    4
#define RTE     4
#define T0CS    5
#define RTS     5
#define INTEDG  6
#define RBPU_   7

/* PIE1 register bits */
#define TMR1IE  0
#define TMR2IE  1
#define CCP1IE  2
#define SSPIE   3
#define TXIE    4
#define RCIE    5
#define ADIE    6
#define PSPIE   7

/* PIE2 Bits */
#define CCP2IE  0
#define BCLIE   3
#define EEIE    4

/* PCON register bits */
#define BOR_    0
#define NOT_BOR 1
#define POR_    1
#define NOT_POR 1

/* SSPSTAT register bits */
#define BF      0
#define UA      1
#define RW_     2
#define R       2
#define W_      2
#define S       3
#define P       4
#define DA_     5
#define D       5
#define A_      5
#define CKE     6
#define SMP     7

/* ADCON1 Bits */
#define PCFG0   0
#define PCFG1   1
#define PCFG2   2
#define PCFG3   3
#define ADFM    7

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

/* Save context when handling interrupts */
#asm
     org  4
     movwf  temp_WREG     ;goes to 0x7F             0004h
     swapf  STATUS,W      ;                         0005h
     clrf   STATUS        ; select RAM bank zero    0006h
     movwf  temp_STATUS   ;Save STATUS              0007h
     movf   PCLATH, W     ;                         0008h
     movwf  temp_PCLATH   ;Save PCLATH              0009h
     clrf   PCLATH        ;Clear PCLATH             000ah
#endasm

#pragma memory ROM [ROM_SIZE - 0x0E]  @ 0x0E;

#ifdef NOLONG
#asm
     MACRO PUSH
        movf   __WImage,W    ;
        movwf  temp_WImage   ;Save __WImage
        movf   FSR,W         ;
        movwf  temp_FSR      ;Save FSR
        movf   __FSRImage,W  ;
        movwf  temp_FSRImage ;Save __FSRImage
     ENDM
#endasm
#else
#asm
     MACRO PUSH
        movf   __WImage,W    ;
        movwf  temp_WImage   ;Save __WImage
        movf   FSR,W         ;
        movwf  temp_FSR      ;Save FSR
        movf   __FSRImage,W  ;
        movwf  temp_FSRImage ;Save __FSRImage
        movf  __longAC_L, W  ;
        movwf temp_longAC_L  ;
        movf  __longAC_H, W  ;
        movwf temp_longAC_H  ;
        movf  __longIX_L, W  ;
        movwf temp_longIX_L  ;
        movf  __longIX_H, W  ;
        movwf temp_longIX_H  ;
     ENDM
#endasm
#endif


#ifdef NOLONG
  #asm
    MACRO POP
        CLRF  STATUS ;select RAM bank zero
        MOVF  temp_FSRImage, W
        MOVWF __FSRImage
        MOVF  temp_PCLATH, W
        MOVWF PCLATH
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
    MACRO POP
        CLRF  STATUS ;select RAM bank zero
        MOVF  temp_longIX_H, W
        MOVWF __longIX_H
        MOVF  temp_longIX_L, W
        MOVWF __longIX_L
        MOVF  temp_longAC_H, W
        MOVWF __longAC_H
        MOVF  temp_longAC_L, W
        MOVWF __longAC_L
        MOVF  temp_FSRImage, W
        MOVWF __FSRImage
        MOVF  temp_WImage, W
        MOVWF __WImage
        MOVF  temp_PCLATH, W
        MOVWF PCLATH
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

#ifdef __ICD__
#pragma __CONFIG @ 0x0000 = 0; /* put a NOP at 0x0000 */
#endif /* __ICD__ */

#endif
