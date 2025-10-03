#ifndef __16C716_H
#define __16C716_H
/* MPC Code Development System
 * Header file for the Microchip PIC16C716
 *      16C716.H
 * This code may be adapted for any purpose
 * when used with the MPC Code Development
 * System.  No warranty is implied or given
 * as to their usability for any purpose.
 *
 * (c) Copyright 2001 Byte Craft Limited
 * 421 King Street North, Waterloo, Ontario Canada, N2J 4E4
 * VOICE: 1 (519) 888 6911
 * FAX  : 1 (519) 746 6751
 * email: support@bytecraft.com
 *
 * REVISION HISTORY
 * V0.00 WB 18 Jan 2001 Initial Version.
 * V0.01 WB 24 Jan 2001 Added TRISCCP at 0x87.
 */
/* Processor core */
#pragma has PIC14; /* use 14 bit core instruction set */
/* Procssor type */
#pragma has PIC16C716; /* enable any PIC16C716 specific options */
/* Reset and Interrupt vectors */
#pragma vector __RESET @ 0x0000; /* the device starts execution at 0x0000 */
/* this pragma directive will have the compiler place
 * 'goto __INT;' at the interrupt vector if you
 * have a function named __INT */
#pragma vector __INT   @ 0x0004;
/* Data Memory */
/* if the user defines the symbol NOLONG before this file is
 * included the 16bit compiler temporary variables will not
 * be allocated space */
#ifdef NOLONG  /*no 16 bit variables used*/
/* bank0 goes from 0x20 to 0x7F
 * 3 bytes of unbanked ram and 5 bytes of banked ram
 * are reserved for the compiler */
#define B0START (0x20+5)
#else   /* Normal case */
/* bank0 goes from 0x20 to 0x7F
 * all 7 bytes of unbanked ram and 9 bytes of banked ram
 * are reserved for the compiler */
#define B0START (0x20+9)
#endif /* NOLONG */
#define B1START 0xA0
#define B0SIZE 0x70-B0START
#define B1SIZE 32
#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;
/*
 * BANK0 U=unbanked B=banked
 *  0x20                     0x7F
 *  |                        |
 *  |                   0x70 |
 *  |                   |    |
 *  v                   v    v
 * |BBBBBBBBBBBBBBBBBBBBUUUUUU|
 * |<>------------------<-->|
 *  ^-- temp_WImage     ^-- temp_WREG
 *      temp_STATUS         __WImage
 *      temp_FSRImage       __FSRImage
 *      temp_FSR            __longIX (2 bytes)
 *      temp_PCLATH         __longAC (2 bytes)
 *      temp_longIX (2 bytes)
 *      temp_longAC (2 bytes)
 */
#define MAXROM  0x0800   /* Total program memory space ( 4K words) */
char temp_WREG     @ 0x7F;
char __WImage      @ 0x7E;
char __FSRImage    @ 0x7D;
char temp_WImage   @ 0x20;
char temp_STATUS   @ 0x21;
char temp_PCLATH   @ 0x22;
char temp_FSR      @ 0x23;
char temp_FSRImage @ 0x24;
#ifndef NOLONG /* 16 bit variable are used */
  long __longAC      @  0x7B;
  char __longAC_L    @  0x7B;
  char __longAC_H    @  0x7C;
  long __longIX      @  0x79;
  char __longIX_L    @  0x79;
  char __longIX_H    @  0x7A;
  char temp_longAC_L @  0x25;
  char temp_longAC_H @  0x26;
  char temp_longIX_L @  0x27;
  char temp_longIX_H @  0x28;
#endif
/* Working (W) register */
registerw  WREG;
/* Special-purpose Registers */
#pragma portrw INDF   @ 0x00,0x80; /* indirect file */
#pragma portrw TMR0   @ 0x01;      /* timer 0 */
#pragma portrw PCL    @ 0x02,0x82; /* program counter low */
#pragma portrw STATUS @ 0x03,0x83; /* status register */
#define C      0 /* carry/borrow */
#define DC     1 /* digit carry/borrow */
#define Z      2 /* zero */
#define NOT_PD 3 /* power-down */
#define PD_    3 /* power-down */
#define NOT_TO 4 /* time-out bit */
#define TO_    4 /* time-out bit */
#define RP0    5 /* register bank select */
#define RP1    6 /* register bank select */
#define IRP    7 /* indirect register select */
#pragma portrw FSR      @ 0x04,0x84; /* file select register */
#pragma portrw PORTA    @ 0x05; /* PORTA data register */
#pragma portrw PORTB    @ 0x06; /* PORTB data register */
#pragma portrw PCLATH   @ 0x0A,0x8A; /* program counter high latch */
#pragma portrw INTCON   @ 0x0B,0x8B; /* interrupt configuration register */
#define RBIF 0 /* RB port change interrup flag */
#define INTF 1 /* RB0/INT external interrupt flag */
#define T0IF 2 /* TMR0 overflow interrupt flag */
#define RBIE 3 /* RB port change interrupt enable */
#define INTE 4 /* RB0/INT external interrupt enable */
#define T0IE 5 /* TMR0 overflow interrupt enable */
#define PEIE 6 /* peripheral interrupt enable bit */
#define GIE  7 /* global interrupt enable */
#pragma portrw PIR1     @ 0x0C; /* peripheral interrupt register 1 */
#define TMR1IF 0 /* TMR1 overflow interrupt flag */
#define TMR2IF 1 /* TMR2 to PR2 match interrupt flag */
#define CCP1IF 2 /* CCP1 interrupt flag */
#define SSPIF  3 /* synchronous serial port interrupt flag */
#define ADIF   6 /* A/D converter interrupt flag bit */
#define BCLIF 3 /* bus collision interrupt flag */
#define LVDIF 7 /* low-voltage detect interrupt flag */
#pragma portrw TMR1L @ 0x0E; /* lsB of 16bit TMR1 */
#pragma portrw TMR1H @ 0x0F; /* msB of 16bit TMR1 */
#pragma portrw T1CON @ 0x10; /* timer1 control register */
#define TMR1ON  0 /* timer1 on bit */
#define TMR1CS  1 /* timer1 clock source select bit */
#define T1SYNC_ 2 /* timer1 external clock input synchronization control */
#define T1OSCEN 3 /* timer1 oscillator enable control bit */
#define T1CKPS0 4 /* timer1 input clock prescale select bit */
#define T1CKPS1 5 /* timer1 input clock prescale select bit */
#pragma portrw TMR2     @ 0x11;
#pragma portrw T2CON    @ 0x12; /* timer2 control register */
#define T2CKPS0 0 /* timer2 clock prescale select bit */
#define T2CKPS1 1 /* timer2 clock prescale select bit */
#define TMR2ON  2 /* timer2 on bit */
#define TOUTPS0 3 /* timer2 output postscale select bit */
#define TOUTPS1 4 /* timer2 output postscale select bit */
#define TOUTPS2 5 /* timer2 output postscale select bit */
#define TOUTPS3 6 /* timer2 output postscale select bit */
#pragma portrw CCPR1L  @ 0x15; /* capture/compare/PWM register 1 LSB */
#pragma portrw CCPR1H  @ 0x16; /* capture/compare/PWM register 1 MSB */
#pragma portrw CCP1CON @ 0x17; /* CCP1 control register */
#define CCP1M0 0 /* ECCP1 mode select bit */
#define CCP1M1 1 /* ECCP1 mode select bit */
#define CCP1M2 2 /* ECCP1 mode select bit */
#define CCP1M3 3 /* ECCP1 mode select bit */
#define DC1B0  4 /* PWM duty cycle least significat bits */
#define DC1B1  5 /* PWM duty cycle least significat bits */
#define PWM1M0 6 /* PWM output configuration */
#define PWM1M1 7 /* PWM output configuration */
#pragma portrw ADRES  @ 0x1E;
#pragma portrw ADRESH @ 0x1E;
#pragma portrw ADCON0 @ 0x1F; /* A/D control register 0 */
#define ADON  0 /* A/D on bit */
#define GO    2 /* A/D conversion status bit */
#define DONE_ 2 /* A/D conversion status bit */
#define CHS0  3 /* analog channel select bit */
#define CHS1  4 /* analog channel select bit */
#define CHS2  5 /* analog channel select bit */
#define ADCS0 6 /* A/D conversion clock select bit */
#define ADCS1 7 /* A/D conversion clock select bit */
#pragma portrw OPTION   @ 0x81;
#define PS0    0 /* prescaler rate select */
#define PS1    1 /* prescaler rate select */
#define PS2    2 /* prescaler rate select */
#define PSA    3 /* prescaler assignment bit */
#define T0SE   4 /* TMR0 source edge select bit */
#define T0CS   5 /* TMR0 clock source select bit */
#define INTEDG 6 /* interrupt edge select */
#define RBPU_  7 /* PORTB pull-up enable bit */
#pragma portrw TRISA   @ 0x85; /* PORTA tri-state register */
#pragma portrw TRISB   @ 0x86; /* PORTB tri-state register */
#pragma portrw TRISCCP @ 0x86; /* PORTCCP tri-state register */
#pragma portrw PIE1  @ 0x8C; /* peripheral interrupt enable register */
#define TMR1IE 0 /* TMR1 overflow interrupt enable */
#define TMR2IE 1 /* TMR2 to PR2 match interrupt enable */
#define CCP1IE 2 /* CCP1 interrupt enable */
#define SSPIE  3 /* synchronous serial port interrupt enable */
#define ADIE   6 /* A/D converterr interrupt enable */
#define BCLIE 3 /* bus collision interrupt enable */
#define LVDIE 7 /* low-voltage detect interrupt */
#pragma portrw PCON     @ 0x8E; /* power control register */
#define BOR_ 0 /* brown out reset status bit */
#define POR_ 1 /* power on reset status bit */
#define OSCF 3 /* oscillator speed */
#pragma portrw PR2 @ 0x92; /* timer 2 period register */
#pragma portrw ADCON1 @ 0x9F; /* A/D control register 1 */
#define ADFM  7 /* A/D result format select bit */
#define VCFG2 6 /* voltage reference configuration bit */
#define VCFG1 5 /* voltage reference configuration bit */
#define VCFG0 4 /* voltage reference configuration bit */

#define CONFIG_ADDRESS 0x2007 /* location to store fuse configuration information in HEX file */
#define FOSC_LP     0b11111111111100 /* ceramic resonator */
#define FOSC_XT     0b11111111111101 /* crystal */
#define FOSC_HS     0b11111111111110 /* high frequency crystal */
#define FOSC_EC     0b11111111111111 /* I/O function on clock pins */
#define WDTE_ON     0b11111111111111 /* WDT on */
#define WDTE_OFF    0b11111111111011 /* WDT off */
#define PWRTE       0b11111111110111 /* power up timer enable */
#define PWRTE_OFF   0b11111111111111 /* power up timer disable */
#define BODEN_OFF   0b11111110111111 /* brown out detect reset disable */
#define BODEN       0b11111111111111 /* brown out detect reset disable */
#define CP0400_07ff 0b11111011111111 /* Code protect 0400 07ff */
#define CP0200_07ff 0b11110111111111 /* Code protect 0200 07ff */
#define CP0000_07ff 0b11110011111111 /* Code protect 0000 07ff */

/* These symbol definitions are meant to be used like this
 * #pragma __CONFIG @ CONFIG_ADDRESS = CP & WDTD & FOSC_HS; */

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

/* have the compiler start generating code after
 * the interrupt vector */
#pragma memory ROM [MAXROM - 0x05]  @ 0x05;

#ifdef NOLONG
#asm
     MACRO PUSH
        movwf  temp_WREG     ;goes to 0x7F
        swapf  STATUS,W      ;
        clrf   STATUS        ;
        movwf  temp_STATUS   ;Save STATUS
        movf   PCLATH, W     ;
        movwf  temp_PCLATH   ;Save PCLATH
        movf   __WImage,W    ;
        movwf  temp_WImage   ;Save __WImage
        movf   FSR,W         ;
        movwf  temp_FSR      ;Save FSR
        movf   __FSRImage,W  ;
        movwf  temp_FSRImage ;Save __FSRImage
     ENDM
#endasm
#else /* NOLONG */
#asm
     MACRO PUSH
        movwf  temp_WREG     ;goes to 0x7F
        swapf  STATUS,W      ;
        clrf   STATUS        ;
        movwf  temp_STATUS   ;Save STATUS
        movf   PCLATH, W     ;
        movwf  temp_PCLATH   ;Save PCLATH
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
                ;RP1 and RP0 must be cleared because
                ;the temp_XXX variables are location in
                ;bank 0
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
        MOVWF STATUS        ;RP0 restored
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W   ;W restored
    ENDM
  #endasm
#else /* NOLONG */
  #asm
    MACRO POP
                ;RP1 and RP0 must be cleared because
                ;the temp_XXX variables are location in
                ;bank 0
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
        MOVWF STATUS       ;RP0 restored
        SWAPF temp_WREG,F
        SWAPF temp_WREG,W  ;W restored
    ENDM
  #endasm
#endif /* NOLONG */
/* the SaveContext() and RestoreContext() macros
 * are used inside the 'void __INT(void)' interrupt
 * sub routine to save and restore compiler temporary
 * variables */
#define SaveContext()     #asm " PUSH"
#define RestoreContext()  #asm " POP"
#endif /* __16C716_H */
