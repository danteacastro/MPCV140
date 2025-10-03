#ifndef __16C662_H
#define __16C662_H
/*
        MPC Code Development System
        Header file for PIC16C662

                        16C662.H

        (c) Copyright 1995,96  Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

V1.00 AL initial version
V1.01 AL 12/11/99 modified to support RAM aliasing
                  modified the placement of compiler temporary registers
*/

/* Processor core */
#pragma has PIC14;

/* Procssor type */
#pragma has PIC16C662;

/* Reset and Interrupt vectors */
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x000B;

/* ROM and RAM size/starting address */
#define MAXROM  0x1000   /* Total program memory space (4096 words) */
#pragma memory ROM [MAXROM - 0x05]  @ 0x05;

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

/* Working (W) register */
registerw  WREG;

/* Special-purpose Registers, Bank 0 */
#pragma portrw INDF       @ 0x00,0x80;
#pragma portrw TMR0       @ 0x01;
#pragma portrw PCL        @ 0x02,0x82;
#pragma portrw STATUS     @ 0x03,0x83; /* status register (address 0x3 and 0x83 */
#define C       0 /* carry and !borrow bit */
#define DC      1 /* digit carry and !borrow bit */
#define Z       2 /* zero bit */
#define PD_     3 /* power down bit */
#define TO_     4 /* time-out bit */
#define RP0     5 /* register bank select bit */
#define RP1     6 /* register bank select bit */
#define IRP     7 /* register bank select bit (used for indirect addressing) */
#pragma portrw FSR        @ 0x04,0x84;
#pragma portrw PORTA      @ 0x05;
#define AN0     0 /* comparator input */
#define AN1     1 /* comparator input */
#define AN2     2 /* comparator input */
#define VREF    2 /* Vref output */
#define AN3     3 /* comparator input */
#define T0CKI   4 /* external clock input for TMR0 */
#pragma portrw PORTB      @ 0x06;
#define INT     0 /* external interrupt input */
#pragma portrw PORTC      @ 0x07;
#pragma portrw PORTD      @ 0x08;
#define PSP0 0 /* parallel slave port bit0 */
#define PSP1 1 /* parallel slave port bit1 */
#define PSP2 2 /* parallel slave port bit2 */
#define PSP3 3 /* parallel slave port bit3 */
#define PSP4 4 /* parallel slave port bit4 */
#define PSP5 5 /* parallel slave port bit5 */
#define PSP6 6 /* parallel slave port bit6 */
#define PSP7 7 /* parallel slave port bit7 */
#pragma portrw PORTE      @ 0x09;
#pragma portrw PCLATH     @ 0x0A,0x8A; /* program counter latch high */
#pragma portrw INTCON     @ 0x0B,0x8B;
#define RBIF    0 /* RB port change interrupt flag bit */
#define INTF    1 /* RB0/INT external interrupt occurred */
#define T0IF    2 /* TMR0 overflow interrupt flag bit */
#define RBIE    3 /* RB port change interrupt enable bit */
#define INTE    4 /* RB0/INT external interrupt enable bit */
#define T0IE    5 /* TMR0 overflow interrupt enable bit */
#define PEIE    6 /* peripheral interrupt enable bit */
#define GIE     7 /* global interrupt enable bit */
#pragma portrw PIR1       @ 0x0C;
#define CMIF    6 /* comparator interrupt flag bit */
#define PSPIF   7 /* parallel slabe port interrupt flag bit */
#pragma portrw CMCON      @ 0x1F;
#define CM0     0 /* comparator mode */
#define CM1     1 /* comparator mode */
#define CM2     2 /* comparator mode */
#define CIS     3 /* comparator input switch */
#define C1OUT   6 /* comparator 1 output */
#define C2OUT   7 /* comparator 2 output */

/* Special-purpose Registers, Bank 1 */
#pragma portrw OPTION     @ 0x81;
#define PS0     0 /* prescaler rate select bit */
#define PS1     1 /* prescaler rate select bit */
#define PS2     2 /* prescaler rate select bit */ 
#define PSA     3 /* prescaler assignement bit */
#define RTE     4 /* Old name */
#define T0SE    4 /* TMR0 source edge select bit */
#define RTS     5 /* Old name */
#define T0CS    5 /* TMR0 clock source select bit */
#define INTEDG  6 /* interrupt edge select bit */
#define RBPU_   7 /* PORTB pull-up enable bit */
#pragma portrw TRISA      @ 0x85;
#pragma portrw TRISB      @ 0x86;
#pragma portrw TRISC      @ 0x87;
#pragma portrw TRISD      @ 0x88;
#pragma portrw TRISE      @ 0x89;
#define PSPMODE 4 /* parallel slave port mode select bit */
#define IBOV 5 /* input buffer overflow detect bit */
#define OBF 6 /* output buffer full status bit */
#define IBF 7 /* input bufferr full status bit */
#pragma portrw PIE1       @ 0x8C;
#define CMIE    6 /* comparator interrupt enable bit */
#define PSPIE   7 /* parallel slave port read/write interrupt enable bit */
#pragma portrw PCON       @ 0x8E;
#define BOR_    0 /* brown-out reset status bit */
#define POR_    1 /* power-on reset status bit */
#define PER_    2 /* memory parity error reset status bit */
#define MPEEN   7 /* memory parity error circuitry status bit */
#pragma portrw VRCON      @ 0x9F;
#define VR0     0 /* Vref value selection */
#define VR1     1 /* Vref value selection */
#define VR2     2 /* Vref value selection */
#define VR3     3 /* Vref value selection */
#define VRR     5 /* Vref range selection */
#define VROE    6 /* Vref output enable */
#define VREN    7 /* Vref enable */


/* Save context when handling interrupts */
#asm
     org  4
     movwf  temp_WREG     ;                         0004h
     swapf  STATUS,W      ;                         0005h
     bcf    STATUS,RP0    ;                         0006h
     movwf  temp_STATUS   ;Save STATUS              0007h
     movf   PCLATH, W     ;                         0008h
     movwf  temp_PCLATH   ;Save PCLATH              0009h
     clrf   PCLATH        ;Clear PCLATH             000Ah
#endasm

#pragma memory ROM [MAXROM - 0x0E]  @ 0x0E;

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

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
        BCF   STATUS,RP0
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
        BCF   STATUS,RP0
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
