#ifndef __16F627_H
#define __16F627_H
/* MPC Code Development System
 * Header file for the Microchip PIC16F627
 *      16F627.H
 * This code may be adapted for any purpose
 * when used with the MPC Code Development
 * System.  No warranty is implied or given
 * as to their usability for any purpose.
 * 
 * (c) Copyright 1999 Byte Craft Limited
 * 421 King St.N., Waterloo, ON, Canada, N2J 4E4
 * VOICE: 1 (519) 888 6911
 * FAX  : 1 (519) 746 6751
 * email: support@bytecraft.com
 * 
 * REVISION HISTORY
 * V1.00  WB 10/00 Initial Version
 *
 * V1.01  DG 11/01  
 * removed PORTC @ 0x07 does not exist
 * removed SSPIF in PIR1 register does not exist
 * removed PIR2 register bits do not exist
 * removed SSPIE in register PIE1 does not exist
 * removed PIE2 register bits do not exist
 * removed EEINTF register bits do not exist
 * removed SSPCON2 register bits do not exist
 * removed SSPSTAT register bits do not exist
 * renamed bit ADIF to CMIF in PIR1 register
 * renamed bit PSPIF to EEIF in PIR1 register
 * renamed RA0 to AN0 in PORTA
 * renamed RA1 to AN1 in PORTA
 * renamed RA2 to AN2 in PORTA
 * renamed RA3 to AN3 in PORTA
 * renamed RA4 to T0CKI in PORTA
 * renamed RB0 to INT in PORTB
 * renamed RB1 to RX in PORTB
 * renamed RB2 to TX in PORTB
 * renamed RB3 to CCP1 in PORTB
 * renamed RB4 to PGM in PORTB
 * renamed RB7 to T1OSI in PORTB 
 * renamed BOR_ to BOD_ in PCON register
 * added CCP1CON register bits
 * added VREF bit 2 to PORTA
 * added MCLR_ bit 5 to PORTA 
 * added THV bit 5 to PORTA
 * added OSC2 bit 6 to PORTA
 * added CLKOUT bit 6 to PORTA
 * added OSC1 bit 7 to PORTA
 * added CLKIN bit 7 to PORTA 
 * added DT bit 1 to PORTB
 * added CK bit 2 to PORTB
 * added T1CKI bit 6 to PORTB
 * added C1INV bit 4 to register CMCON 
 * added C2INV bit 5 to register CMCON
 * added OSCF bit 3 to register PCON
 * added TXSTA Transmit Status and Control Register bits
 * added RCSTA Receive Status And Control Register bits
 * added EEADR Register bits

 
 *V1.02 DG 11/01
 * removed TRISC @ 0x87 does not exist
 * added address 0x101 to register TMR0
 * added addresses 0x82,0x102,0x182 to register PCL
 * added addresses 0x83,0x103,0x183 to register Status 
 * added addresses 0x84,0x104,0x184 to FSR register
 * added address 0x106 to PORTB register
 * added addresses 0x8A,0x10A,0x18A to PCLATH register
 * added addresses 0x8B,0x10B,0x18B to INCON register
 * added address 0x181 to OPTION register
 * added address 0x186 to TRISB register
 
 * added following #define statements NOBANKSIZE (0x10-3) if no 16 bit variables are used 
   and #define NOBANKSIZE (0x10-7) if 16 bit variables are used
 * added #pragma memory RAM register [NOBANKSIZE] @ NOBANKSTART; 
   
 * changed POR_ changed from bit 0 to bit 1 in PCON register
 * changed address of define statement from 0x170 to 0x150 in #define B2SIZE 0x150-B2START 
 
 *V1.03 DG 11/01
 * changed MAXROM from 0x800 to 0x400

 *V1.04 DG 11/01
 * changed B0SIZE from 0x80-BOSTART TO 0x70-B0START

 *V1.05 DG 11/01
 * added addresses 0xFF,0x17F,0x1FF to temp_WREG
 * added addresses 0xFE,0x17E,0x1FE to __WImage
 * added addresses 0xFD,0x17D,0x1FD to __FSRImage
 * added addresses 0xFB,0x17B,0x1FB to __longAC
 * added addresses 0xFB,0x17B,0x1FB to __longAC_L
 * added addresses 0xFC,0x17C,0x1FC to __longAC_H
 * added addresses 0xF9,0x179,0x1F9 to __longIX
 * added addresses 0xF9,0x179,0x1F9 to __longIX_L
 * added addresses 0xFA,0x17A,0x1FA to __longIX_H
 * added addresses 0x80,0x100,0x180 to register INDF 
 */

/* Processor core */
#pragma has PIC14;

/* Reset and interrupt vectors */
#pragma vector __RESET @ 0x0000; 
#pragma vector __INT   @ 0x0004;

/*Data Memory*/
#ifdef NOLONG  /*no 16 bit variables used*/ 
/*      bank0 goes from 0x20 to 0x7F
        3 bytes of unbanked ram and 5 bytes of banked ram
        are reserved for the compiler */
#define B0START 0x20+5
#define B0SIZE 0x70-B0START
#define NOBANKSIZE (0x10-3) 

#else   /* Normal case */
/*      bank0 goes from 0x20 to 0x7F
        all 7 bytes of unbanked ram and 9 bytes of banked ram
        are reserved for the compiler */
#define B0START 0x20+9
#define B0SIZE 0x70-B0START
#define NOBANKSIZE (0x10-7) 
#endif /* NOLONG */

#define B1START 0xA0
#define B2START 0x120
#define B1SIZE 0xF0-B1START
#define B2SIZE 0x150-B2START 

#define NOBANKSTART 0x70,0xF0,0x170,0x1F0
#pragma memory RAM register [NOBANKSIZE] @ NOBANKSTART; 
 


#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;
#pragma memory RAM bank2 [B2SIZE] @ B2START;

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

/* Special-purpose registers, Bank 0 */
#pragma portrw INDF   @ 0x00,0x80,0x100,0x180; 
#pragma portrw TMR0   @ 0x01,0x101; 
#pragma portrw PCL    @ 0x02,0x82,0x102,0x182; 
#pragma portrw STATUS @ 0x03,0x83,0x103,0x183; 
#pragma portrw FSR    @ 0x04,0x84,0x104,0x184; 
#pragma portrw PORTA  @ 0x05;
#pragma portrw PORTB  @ 0x06,0x106; 
#pragma portrw PCLATH @ 0x0A,0x8A,0x10A,0x18A; 
#pragma portrw INTCON @ 0x0B,0x8B,0x10B,0x18B; 
#pragma portrw PIR1   @ 0x0C;
#pragma portrw TMR1L  @ 0x0E;
#pragma portrw TMR1H  @ 0x0F;
#pragma portrw T1CON  @ 0x10;
#pragma portrw TMR2   @ 0x11;
#pragma portrw T2CON  @ 0x12;
#pragma portrw CCPR1L @ 0x15;
#pragma portrw CCPR1H @ 0x16;
#pragma portrw CCP1CON @ 0x17;
#pragma portrw RCSTA  @ 0x18; /* receive status and control register */
#define RX9D 0 /* 9th bit of received data (can be parity bit) */
#define OERR 1 /* overrun error bit */
#define FERR 2 /* framing error bit */
#define CREN 4 /* continuous receive enable bit */
#define SREN 5 /* single receive enable bit */
#define RC9  6 /* 9-bit receive enable bit */
#define SPEN 7 /* serial port enable bit */
#pragma portrw TXREG  @ 0x19;
#pragma portrw RCREG  @ 0x1A;
#pragma portrw CMCON  @ 0x1F;

/* Special-purpose registers, Bank 1 */
#pragma portrw OPTION @ 0x81,0x181; 
#pragma portrw TRISA  @ 0x85;
#pragma portrw TRISB  @ 0x86,0x186; 
#pragma portrw PIE1   @ 0x8C;
#pragma portrw PCON   @ 0x8E;
#pragma portrw PR2    @ 0x92;
#pragma portrw TXSTA  @ 0x98; /* transmit status and control register */
#define TX9D 0 /* 9th bit of transmit data (can be parity) */
#define TRMT 1 /* transmit shift register status bit */
#define BRGH 2 /* high baud rate select bit */
#define SYNC 4 /* USART mode select bit */
#define TXEN 5 /* transmit enable bit */
#define TX9  6 /* 9-bit transmit enable */
#define CSRC 7 /* clock source select bit */
#pragma portrw SPBRG  @ 0x99;
#pragma portrw EEDATA @ 0x9A;
#pragma portrw EEADR  @ 0x9B;
#pragma portrw EECON1 @ 0x9C;
#pragma portrw EECON2 @ 0x9D;
#pragma portrw VRCON  @ 0x9F;

// STATUS register bits
#define C      0 // Carry/borrow_ bit
#define DC     1 // Digit carry/borrow_ bit 
#define Z      2 // Zero bit
#define PD_    3 // Power-down bit
#define TO_    4 // Time-out bit
#define RP0    5 // Register Bank Select bit(direct addressing)
#define RP1    6 // Register Bank Select bit(direct addressing)
#define IRP    7 // Register Bank Select bit(indirect addressing)

// INTCON register bits
#define RBIF   0 // RB Port Change Interrupt Flag bit
#define INTF   1 // RB0/INT External Interrupt Flag bit
#define T0IF   2 // TMR0 Overflow Interrupt Flag bit
#define RBIE   3 // RB Port Change Interrupt Enable bit
#define INTE   4 // RB0/INT External Interrupt Enable bit
#define T0IE   5 // TMR0 Overflow Interrupt Enable bit
#define PEIE   6 // Peripheral Interrupt Enable bit
#define GIE    7 // Global Interrupt Enable bit

// PIR1 register bit
#define TMR1IF  0 // TMR1 Overflow Interrupt Flag bit
#define TMR2IF  1 // TMR2 to PR2 Match Interrupt Flag bit 
#define CCP1F   2 // CCP1 Interrupt Flag bit
#define TXIF    4 // USART Transmit Interrupt Flag bit 
#define RCIF    5 // USART Receive Interrupt Flag bit
#define CMIF    6 // Comparator Interrupt Flag bit
#define EEIF    7 // EEPROM Write Operation Interrupt Flag bit


// T1CON register bits
#define TMR1ON  0  // Timer1 On bit
#define TMR1CS  1  // Timer1 Clock Source Select bit 
#define T1SYNC_ 2  // Timer1 External Clock Input Synchronization Control bit
#define T1OSCEN 3  // Timer1 Oscillator Enable Control bit
#define T1CKPS0 4  // Timer 1 Input Clock Prescale Select bit
#define T1CKPS1 5  // Timer 1 Input Clock Prescale Select bit 

// T2CON register bits
#define T2CKPS0 0 // Timer2 Clock Prescale Select bit
#define T2CKPS1 1 // Timer2 Clock Prescale Select bit
#define TMR2ON  2 // Timer2 On bit
#define TOUTPS0 3 // Timer2 Output Postscale Select bit
#define TOUTPS1 4 // Timer2 Output Postscale Select bit
#define TOUTPS2 5 // Timer2 Output Postscale Select bit
#define TOUTPS3 6 // Timer2 Output Postscale Select bit

// CCP1CON register bits 
#define CCP1M0  0 // CCPx Mode Select bit
#define CCP1M1  1 // CCPx Mode Select bit
#define CCP1M2  2 // CCPx Mode Select bit
#define CCP1M3  3 // CCPx Mode Select bit
#define CCP1Y   4 // PWM Least Significant bit
#define CCP1X   5 // PWM Least Significant bit

// CCP2CON register bits
#define CCP2M0  0
#define CCP2M1  1
#define CCP2M2  2
#define CCP2M3  3
#define CCP2Y   4
#define CCP2X   5

// PIE1 register bits
#define TMR1IE  0 // TMR1 Overflow Interrupt Enable bit
#define TMR2IE  1 // TMR2 to PR2 Match Interrupt Enable bit 
#define CCP1IE  2 // CCP1 Interrupt Enable bit
#define TXIE    4 // USART Transmit Interrupt Enable bit
#define RCIE    5 // USART Receive Interrupt Enable bit
#define ADIE    6 // Comparator Interrupt Enable bit
#define PSPIE   7 // EE Write Complete Interrupt Enable bit



// EECON1 register bits
#define RD      0  // Read Control bit
#define WR      1  // Write Control bit
#define WREN    2  // EEPROM Write Enable bit
#define WRERR   3  // WRERR EEPROM Error Flag bit

// PORTA register bits (special pins only)
#define AN0     0 // Bi-directional I/O port/comparator input
#define AN1     1 // Bi-directional I/O port/comparator input
#define AN2     2 // Bi-directional I/O port/analog/comparator input or VREF output 
#define VREF    2 // Bi-directional I/O port/analog/comparator input or VREF output 
#define AN3     3 // Bi-directional I/O port/analog/comparator input/comparator output
#define T0CKI   4 // Bi-directional I/O port/exteranl clock input for TMR0 or comparator output
#define MCLR_   5 // Input port/master clear
#define THV     5 // Input port/master clear
#define OSC2    6 // Bi-directional I/O port/Oscillator crystal output
#define CLKOUT  6 // Bi-directional I/O port/Oscillator crystal output
#define OSC1    7 // Bi-directional I/O port/oscillator crystal input/external clock source input
#define CLKIN   7 // Bi-directional I/O port/oscillator crystal input/external clock source input


// PORTB register bits (special pins only)
#define INT     0 // Bi-directional I/O port/external interrupt
#define RX      1 // Bi-directional I/O port/USART receive pin/synchronous data I/O
#define DT      1 // Bi-directional I/O port/USART receive pin/synchronous data I/O
#define TX      2 // Bi-directional I/O port/USART transmit pin/synchronous clock I/O
#define CK      2 // Bi-directional I/O port/USART transmit pin/synchronous clock I/O
#define CCP1    3 // Bi-directional I/O port/Capture/Compare/PWM I/O
#define PGM     4 // Bi-directional I/O port/Low voltage programming input pin
#define RB5     5 // Bi-directional I/O port/Wake-up/ Internal Weak pull-up
#define T1OSO   6 // Bi-directional I/O port/Timer1 oscillator output/Timer1 clock input
#define T1CKI   6 // Bi-directional I/O port/Timer1 oscillator output/Timer1 clock input
#define T1OSI   7 // Bi-directional I/O port/Timer1 oscillator input

// CMCON register bit
#define CM0     0
#define CM1     1
#define CM2     2
#define CIS     3
#define C1INV   4   
#define C2INV   5  
#define C1OUT   6
#define C2OUT   7

// OPTION register bits
#define PS0    0 //Prescaler Rate Select bit
#define PS1    1 //Prescaler Rate Select bit
#define PS2    2 //Prescaler Rate Select bit
#define PSA    3 //Prescaler Assignment bit
#define T0SE   4 //TMR0 Source Edge Select bit
#define T0CS   5 //TMR0 Clock Source Select bit
#define INTEDG 6 //Interrupt Edge Select bit
#define RBPU_  7 //PortB Pull-up Enable bit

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



// PCON register bits
#define BOD_ 0 // Brown-out Detect Status bit
#define POR_ 1 // Power-on Reset Status bit
#define OSCF 3 // INTRC/ER oscillator speed



// VRCON register bits
#define VR0     0
#define VR1     1
#define VR2     2
#define VR3     3
#define VRR     5  //VREF Range selection
#define VROE    6  //VREF Output Enable
#define VREN    7  //VREF Enable

// TXSTA Transmit Status and Control Register 
#define TX9D  0 // 9th bit of transmit data (Can be parity bit)
#define TRMT  1 // Transmit Shift Register Status bit
#define BRGH  2 // High Baud Rate Select bit
#define SYNC  4 // USART Mode Select bit
#define TXEN  5 // Transmit Enable bit
#define TX9   6 // 9-bit Transmit Enable bit
#define CSRC  7 // Clock Source Select bit

// RCSTA Receive Status And Control Register 
#define RX9D  0 // 9th bit of received data (Can be parity bit)
#define OERR  1 // Overrun Error bit
#define FERR  2 // Framing Error bit
#define ADEN  3 // Address Detect Enable bit 
#define CREN  4 // Continuous Receive Enable bit
#define SREN  5 // Single Receive Enable bit
#define RX9   6 // 9-bit Receive Enable bit
#define SPEN  7 // Serial Port Enable bit


// EEADR Register 
#define EADR0 0 
#define EADR1 1
#define EADR2 2
#define EADR3 3
#define EADR4 4
#define EADR5 5
#define EADR6 6


// RETFIE macro 
#define __RETFIE() #asm ( retfie)

/* ROM size/starting address */
#define MAXROM 0x400
#define ROMSTART 0x05
#pragma memory ROM [MAXROM - ROMSTART ] @ ROMSTART;

#ifdef NOLONG
  #asm
    MACRO PUSH
        movwf temp_WREG
        swapf STATUS,W
        bcf STATUS,RP0
        bcf STATUS,RP1
        movwf temp_STATUS
        movf  __WImage,W    ; Save __WImage
        movwf temp_WImage   ;
        movf PCLATH,W       ; Save PCLATH
        movwf temp_PCLATH   ;
        clrf PCLATH         ;
        movf  FSR,W         ; Save FSR
        movwf temp_FSR      ;
        movf  __FSRImage,W  ; Save __FSRImage
        movwf temp_FSRImage ;
    ENDM
  #endasm
#else
  #asm  
    MACRO PUSH
        movwf temp_WREG
        swapf STATUS,W
        bcf STATUS,RP0
        bcf STATUS,RP1
        movwf temp_STATUS
        movf  __WImage,W    ; Save __WImage
        movwf temp_WImage   ;
        movf PCLATH,W       ; Save PCLATH
        movwf temp_PCLATH   ;
        clrf PCLATH         ;
        movf  FSR,W         ; Save FSR
        movwf temp_FSR      ;
        movf  __FSRImage,W  ; Save __FSRImage
        movwf temp_FSRImage ;
        movf  __longAC_L, W ; Save __longAC
        movwf temp_longAC_L ;
        movf  __longAC_H, W ;
        movwf temp_longAC_H ;
        movf  __longIX_L, W ; Save __longIX
        movwf temp_longIX_L ;
        movf  __longIX_H, W ;
        movwf temp_longIX_H ;
     ENDM
#endasm
#endif

#ifdef NOLONG
  #asm
    MACRO POP
        BCF   STATUS,RP0
        BCF   STATUS,RP1
        MOVF  temp_FSRImage,W
        MOVWF __FSRImage
        MOVF  temp_PCLATH,W
        MOVWF PCLATH
        MOVF  temp_WImage,W
        MOVWF __WImage
        MOVF  temp_FSR,W
        MOVWF FSR
        SWAPF temp_STATUS,W
        MOVWF STATUS         ;C, Z, RP0, RP1 and IRP restored
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W    ;W restored
    ENDM
  #endasm
#else
  #asm
    MACRO POP
        BCF   STATUS,RP0
        BCF   STATUS,RP1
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
        MOVWF STATUS          ;C, Z, RP0, RP1 and IRP restored
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W     ;W restored
    ENDM
  #endasm
#endif

#define RestoreContext()  #asm " POP"
#define SaveContext()     #asm " PUSH"

#endif /* __16F628_H */

