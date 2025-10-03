#ifndef __16F77_H
#define __16F77_H
/*
        MPC Code Development System
        Header file for PIC16F77

                        16F77.H

        These code may be adapted for any purpose when
        used with the MPC Code Development system.  No
        warranty is implied or given as to their usability
        for any purpose.



        (c) Copyright 2001 Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Bruno Bratti

REVISION HISTORY

V1.01 DG This file was originally modified from 16F76.H.  
         Modifications include: 
                             
     - Added TRISD register and PORTD register which contains 
       input/output port pin or parallel slave bits PSP0,PSP1,
       PSP2,PSP3,PSP4,PSP5,PSP6,PSP7.    
                             
     - Added TRISE and PORTE register bits. PORTE contains:         
          - RD_/AN5 input/output port pin or read control input 
            in Parallel Slave Port mode or analog input.
          
          - WR_/AN6 input/output port pin or write control input 
            in Parallel Slave Port mode or analog input.
          
          - CS_/AN7 input/output port pin or chip select control
            input in Parallel Slave Port mode or analog input.
     
     - TRISE contains:
          - IBF input buffer full status bit.
          - OBF output buffer full status bit.
          - IBOV input buffer overflow detect bit.
          - PSPMODE parallel slave port mode select bit.      
                               
                             
     - Added parallel slave port read/write interrupt flag 
       bit PSPIF to register PIR1.

     - Added parallel slave port read/write enable bit
       PSPIE to register PIE1.
                                                     
 
*/

// Processor core
#pragma has PIC14;

// Processor type
#pragma has PIC14;
//#pragma has PIC16F77;
#pragma has NOBANK707F;

// Reset and Interrupt vectors
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x000B;

/*Data Memory*/
#ifdef NOLONG  /*no 16 bit variables used*/
/*      bank0 goes from 0x20 to 0x7F
        3 bytes of unbanked ram and 5 bytes of banked ram
        are reserved for the compiler */
#define B0START (0x20+5)
#define NOBANKSIZE (0x10-3)
#else   /* Normal case */
/*      bank0 goes from 0x20 to 0x7F
        all 7 bytes of unbanked ram and 9 bytes of banked ram
        are reserved for the compiler */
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
#define NOBANKSTART 0x70,0xF0,0x170,0x1F0

#pragma memory RAM register [NOBANKSIZE] @ NOBANKSTART;
#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;
#pragma memory RAM bank2 [B2SIZE] @ B2START;
#pragma memory RAM bank3 [B3SIZE] @ B3START;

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
#define MAXROM  0x2000   // Total program memory space ( 8K words)
    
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

// Working (W) register
registerw  WREG;

// Special-purpose Registers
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
#pragma portrw ADRES    @ 0x1E;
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
#pragma portrw PR2      @ 0x92;
#pragma portrw SSPADD   @ 0x93;
#pragma portrw SSPSTAT  @ 0x94;
#pragma portrw TXSTA    @ 0x98; /* transmit status and control register */
#define TX9D 0 /* 9th bit of transmit data (can be parity) */
#define TRMT 1 /* transmit shift register status bit */
#define BRGH 2 /* high baud rate select bit */
#define SYNC 4 /* USART mode select bit */
#define TXEN 5 /* transmit enable bit */
#define TX9  6 /* 9-bit transmit enable */
#define CSRC 7 /* clock source select bit */
#pragma portrw SPBRG    @ 0x99;
#pragma portrw ADCON1   @ 0x9F;

// Special Registers For Reading Program Memory On the PIC16F77
#pragma portrw PMDATA   @ 0x10C ;
#pragma portrw PMCON1   @ 0x18C ;
#pragma portrw PMADR    @ 0x10D ;
#pragma portrw PMDATH   @ 0x10E ;
#pragma portrw PMADRH   @ 0x10F ;
//End Of Special Registers for the PIC16F76


// STATUS register bits
#define C               0
#define DC              1
#define Z               2
#define NOT_PD          3
#define PD_             3
#define NOT_TO          4
#define TO_             4
#define RP0             5
#define RP1             6
#define IRP             7

// PORTA register bits (only special pins)
#define AN0             0
#define AN1             1
#define AN2             2
#define AN3             3
#define T0CKI           4
#define AN4             5
#define SS_             5

// PORTB register bits (only special pins)
#define INT     0

// PORTC register bits (only special pins)
#define T1CKI   0
#define T1OSI   0
#define T1OSO   1
#define CCP2    1
#define CCP1    2
#define SCK     3
#define SCL     3
#define SDI     4
#define SDA     4
#define SDO     5
#define TX      6
#define CK      6
#define RX      7
#define DT      7

// PORTD register bits (only special pins)
#define PSP0    0  
#define PSP1    1
#define PSP2    2
#define PSP3    3
#define PSP4    4
#define PSP5    5
#define PSP6    6
#define PSP7    7

// PORTE register bits (only special pins)
#define AN5    0
#define RD_    0
#define AN6    1
#define WR_    1
#define AN7    2
#define CS_    2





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
#define TMR1IF  0
#define TMR2IF  1
#define CCP1IF  2
#define SSPIF   3
#define TXIF    4
#define RCIF    5
#define RXIF    5 // old name
#define ADIF    6
#define PSPIF   7


// PIR2 register bits
#define CCP2IF  0

// T1CON register bits
#define TMR1ON  0
#define TMR1CS  1
#define T1SYNC_ 2
#define T1OSCEN 3
#define T1CKPS0 4
#define T1CKPS1 5

// T2CON register bits
#define T2CKPS0 0
#define T2CKPS1 1
#define TMR2ON  2
#define TOUTPS0 3
#define TOUTPS1 4
#define TOUTPS2 5
#define TOUTPS3 6

// SSPCON register bits
#define SSPM0   0
#define SSPM1   1
#define SSPM2   2
#define SSPM3   3
#define CKP     4
#define SSPEN   5
#define SSPOV   6
#define WCOL    7

// CCP1CON Bits 

#define CCP1M0          0
#define CCP1M1          1
#define CCP1M2          2
#define CCP1M3          3
#define CCP1Y           4
#define CCP1X           5

// CCP2CON register bits
#define CCP2M0  0
#define CCP2M1  1
#define CCP2M2  2
#define CCP2M3  3
#define CCP2Y   4
#define CCP2X   5

// ADCON0 register bits
#define ADON    0
#define GO      2
#define DONE_   2
#define CHS0    3
#define CHS1    4
#define CHS2    5
#define ADCS0   6
#define ADCS1   7

// ADCON1 register bits
#define PCFG0    0
#define PCFG1    1
#define PCFG2    2

// OPTION register bits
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

// PIE1 register bits
#define TMR1IE  0
#define TMR2IE  1
#define CCP1IE  2
#define SSPIE   3
#define TXIE    4
#define RCIE    5
#define ADIE    6
#define PSPIE   7

// PIE2 Bits 
#define CCP2IE          0


// PCON register bits
#define POR_    1

// SSPSTAT register bits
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

// ADCON1 Bits

#define PCFG0           0
#define PCFG1           1
#define PCFG2           2

// TRISE register bits
#define PSPMODE    4
#define IBOV       5
#define OBF        6
#define IBF        7




/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

// Save context when handling interrupts
#asm
     org  4
     movwf  temp_WREG     ;goes to 0x7F             0004h
     swapf  STATUS,W      ;                         0005h
     clrf   STATUS        ;                         0006h
     movwf  temp_STATUS   ;Save STATUS              0007h
     movf   PCLATH, W     ;                         0008h
     movwf  temp_PCLATH   ;Save PCLATH              0009h
     clrf   PCLATH        ;Clear PCLATH             000Ah
#endasm

#pragma memory ROM [MAXROM - 0x0F]  @ 0x0F;




#ifndef QUICK_CONTEXT_SWITCH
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
#else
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
#endif   



#ifndef QUICK_CONTEXT_SWITCH
    #ifdef NOLONG
      #asm
        MACRO POP
            CLRF  STATUS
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
            CLRF  STATUS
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
#else
      #asm
        MACRO POP
            CLRF  STATUS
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
#endif      
    

#define SaveContext()     #asm " PUSH"
#define RestoreContext()  #asm " POP"

#endif

