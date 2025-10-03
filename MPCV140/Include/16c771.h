#ifndef __16C771_H
#define __16C771_H
/* MPC Code Development System
 * Header file for the Microchip PIC16C771
 *      16C771.H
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
 * V0.91 AL 12/99 Initial Version.
 */
/* Processor core */
#pragma has PIC14; /* use 14 bit core instruction set */
/* Procssor type */
#pragma has PIC16C771; /* enable any PIC16C771 specific options */
#pragma has NOBANK707F; /* let compiler know about un-banked RAM from 0x70-0x7F */
/* Reset and Interrupt vectors */
#pragma vector __RESET @ 0x0000; /* the device starts execution at 0x0000 */
/* the interrupt vector is at 0x0004 but PCLATH must be saved before a jump to the
 * interrupt sub routine can be performed
 * this pragma directive will make the compiler insert a 'goto __INT;'
 * at location 0x000B */
#pragma vector __INT   @ 0x000B; /* have compiler place interrupt sub routine at 0x000B */
/* Data Memory */
/* if the user defines the symbol NOLONG before this file is
 * included the 16bit compiler temporary variables will not
 * be allocated space */
#ifdef NOLONG  /*no 16 bit variables used*/
/* bank0 goes from 0x20 to 0x7F
 * 3 bytes of unbanked ram and 5 bytes of banked ram
 * are reserved for the compiler */
#define B0START (0x20+5)
#define NOBANKSIZE (0x10-3)
#else   /* Normal case */
/* bank0 goes from 0x20 to 0x7F
 * all 7 bytes of unbanked ram and 9 bytes of banked ram
 * are reserved for the compiler */
#define B0START (0x20+9)
#define NOBANKSIZE (0x10-7)
#endif /* NOLONG */
#define B1START 0xA0
#define B2START 0x110
#define B3START 0x190
#define B0SIZE 0x70-B0START
#define B1SIZE 0xF0-B1START
#define B2SIZE 0x170-B2START
#define NOBANKSTART 0x70,0xF0,0x170,0x1F0
#pragma memory RAM register [NOBANKSIZE] @ NOBANKSTART;
#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;
#pragma memory RAM bank2 [B2SIZE] @ B2START;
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
#define MAXROM  0x1000   /* Total program memory space ( 8K words) */
char temp_WREG     @ 0x7F,0xFF,0x17F,0x1FF;   
char __WImage      @ 0x7E,0xFE,0x17E,0x1FE; 
char __FSRImage    @ 0x7D,0xFD,0x17D,0x1FD; 
char temp_WImage   @ 0x20; 
char temp_STATUS   @ 0x21; 
char temp_PCLATH   @ 0x22; 
char temp_FSR      @ 0x23; 
char temp_FSRImage @ 0x24; 
#ifndef NOLONG /* 16 bit variable are used */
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
#pragma portrw INDF   @ 0x00,0x80,0x100,0x180; /* indirect file */
#pragma portrw TMR0   @ 0x01,0x101; /* timer 0 */
#pragma portrw PCL    @ 0x02,0x82,0x102,0x182; /* program counter low */
#pragma portrw STATUS @ 0x03,0x83,0x103,0x183; /* status register */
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
#pragma portrw FSR      @ 0x04,0x84,0x104,0x184; /* file select register */
#pragma portrw PORTA    @ 0x05; /* PORTA data register */
#pragma portrw PORTB    @ 0x06,0x106; /* PORTB data register */
#pragma portrw PCLATH   @ 0x0A,0x8A,0x10A,0x18A; /* program counter high latch */
#pragma portrw INTCON   @ 0x0B,0x8B,0x10B,0x18B; /* interrupt configuration register */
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
#pragma portrw PIR2     @ 0x0D; /* peripheral interrupt register 2 */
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
#pragma portrw SSPBUF @ 0x13; /* sync serial port receive buffer/transimit register */
#pragma portrw SSPCON @ 0x14; /* sync serial port control register */
#define SSPM0 0 /* synchronous serial port mode select bit */
#define SSPM1 1 /* synchronous serial port mode select bit */
#define SSPM2 2 /* synchronous serial port mode select bit */
#define SSPM3 3 /* synchronous serial port mode select bit */
#define CKP   4 /* clock polarity select bit */
#define SSPEN 5 /* synchronous serial port enable bit */
#define SSPOV 6 /* receive overflow indicator bit */
#define WCOL  7 /* write collision detect bit */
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
#pragma portrw OPTION   @ 0x81,0x181;
#define PS0    0 /* prescaler rate select */
#define PS1    1 /* prescaler rate select */
#define PS2    2 /* prescaler rate select */
#define PSA    3 /* prescaler assignment bit */
#define T0SE   4 /* TMR0 source edge select bit */
#define T0CS   5 /* TMR0 clock source select bit */
#define INTEDG 6 /* interrupt edge select */ 
#define RBPU_ 7 /* PORTB pull-up enable bit */
#pragma portrw TRISA @ 0x85; /* PORTA tri-state register */
#pragma portrw TRISB @ 0x86,0x186; /* PORTB tri-state register */
#pragma portrw PIE1  @ 0x8C; /* peripheral interrupt enable register */
#define TMR1IE 0 /* TMR1 overflow interrupt enable */
#define TMR2IE 1 /* TMR2 to PR2 match interrupt enable */
#define CCP1IE 2 /* CCP1 interrupt enable */
#define SSPIE  3 /* synchronous serial port interrupt enable */
#define ADIE   6 /* A/D converterr interrupt enable */
#pragma portrw PIE2     @ 0x8D;
#define BCLIE 3 /* bus collision interrupt enable */
#define LVDIE 7 /* low-voltage detect interrupt */
#pragma portrw PCON     @ 0x8E; /* power control register */
#define BOR_ 0 /* brown out reset status bit */
#define POR_ 1 /* power on reset status bit */
#define OSCF 3 /* oscillator speed */
#pragma portrw SSPCON2  @ 0x91; /* sync serial port control register 2 */
#define SEN     0 /* start condition enable bit */
#define RSEN    1 /* repeated start condition enable bit */
#define PEN     2 /* stop condition enable bit */
#define RCEN    3 /* receive enable bit */
#define ACKEN   4 /* acknowledge sequence enable bit */
#define ACKDT   5 /* acknowledge data bit */
#define ACKSTAT 6 /* acknowledge status bit */
#define GCEN    7 /* general call enable bit */
#pragma portrw PR2 @ 0x92; /* timer 2 period register */
#pragma portrw SSPADD @ 0x93; /* synchronous serial port address register */
#pragma portrw SSPSTAT @ 0x94; /* sync serial port status register */
#define BF     0 /* buffer full status bit */
#define UA     1 /* update address */
#define RW_    2 /* read write */
#define R      2 /* read */
#define W_     2 /* not write */
#define S      3 /* start bit */
#define P      4 /* stop bit */
#define D_OR_A 5 /* data or address indicator */
#define CKE    6 /* SPI clock edge select */
#define SMP    7 /* sample bit */
#pragma portrw WPUB   @ 0x95; /* PORTB weak pull-up control */
#pragma portrw IOCB   @ 0x96; /* PORTB interrupt on change control */
#pragma portrw P1DEL  @ 0x97; /* PWM delay register */
#pragma portrw REFCON @ 0x9B; /* voltage reference control register */
#define VRHEN  7 /* voltage reference high enable bit */
#define VRLEN  6 /* voltage reference low enable bit */
#define VRHOEN 5 /* high voltage reference output enable bit */
#define VRLOEN 4 /* low voltage reference output enable */
#pragma portrw LVDCON   @ 0x9C; /* low-voltage detect control register */
#define LV0   0 /* low voltage detection limit bit */
#define LV1   1 /* low voltage detection limit bit */
#define LV2   2 /* low voltage detection limit bit */
#define LV3   3 /* low voltage detection limit bit */
#define LVDEN 4 /* low-voltage detect power enable bit */
#define BGST  5 /* bandgap stable status flag */
#pragma portrw ANSEL  @ 0x9D; /* analog select register */
#pragma portrw ADRESL @ 0x9E;
#pragma portrw ADCON1 @ 0x9F; /* A/D control register 1 */
#define ADFM  7 /* A/D result format select bit */
#define VCFG2 6 /* voltage reference configuration bit */
#define VCFG1 5 /* voltage reference configuration bit */
#define VCFG0 4 /* voltage reference configuration bit */
#pragma portrw PMDATL @ 0x10C; /* program memory read data low */
#pragma portrw PMADRL @ 0x10D; /* program memory read address low */
#pragma portrw PMDATH @ 0x10E; /* program memory read data high */
#pragma portrw PMADRH @ 0x10F; /* program memory read address high */
#pragma portrw PMCON1 @ 0x18C; /* program memory read control register 1 */
#define RD 0 /* read control bit */
#define CONFIG_ADDRESS 0x2007 /* location to store fuse configuration information in HEX file */
#define FOSC_LP     0b11111111111000 /* ceramic resonator */
#define FOSC_XT     0b11111111111001 /* crystal */
#define FOSC_HS     0b11111111111010 /* high frequency crystal */
#define FOSC_EC     0b11111111111011 /* I/O function on clock pins */
#define FOSC_INTRC  0b11111111111100 /* internal RC oscillator I/O function on clock pins */
#define FOSC_INTRC1 0b11111111111100 /* internal RC oscillator I/O function on clock pins */
#define FOSC_INTRC2 0b11111111111101 /* internal RC oscillator CLKOUT on clock pins */
#define FOSC_ER     0b11111111111110 /* external resistor I/O function on clock pins */
#define FOSC_ER1    0b11111111111110 /* external resistor I/O function on clock pins */
#define FOSC_ER2    0b11111111111111 /* external resistor CLKOUT on clock pins*/
#define WDTD        0b11111111110111 /* disable watch dog timer */
#define PWRTE       0b11111111101111 /* power up timer enable */
#define MCLRD       0b11111111011111 /* don't use RA5 as MCLR pin */
#define BODEN       0b11111110111111 /* brown out detect reset enable bit */
#define BORV0       0b11101111111111 /* brown out reset voltage bit */
#define BORV1       0b11011111111111 /* brown out reset voltage bit */
#define CP          0b00110011111111 /* program memory code protection */
/* These symbol definitions are meant to be used like this 
 * #pragma __CONFIG @ CONFIG_ADDRESS = CP & WDTD & FOSC_HS; */

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

/* Save context when handling interrupts */
#asm
             ; this code is placed at the interrupt vector
     org  4
             ; store W to an unbanked RAM location
     movwf  temp_WREG     ;goes to 0x7F             0004h
             ; use the swapf instruction to move the status
             ; register into the W register
             ; swapf is used instead of movf because it doesn't
             ; affect the STATUS.Z bit
     swapf  STATUS,W      ;                         0005h
             ; clear IRP,RP1 and RP0
             ;RP1 and RP0 must be cleared because
             ;the temp_XXX variables are location in
             ;bank 0
             ;IRP must be cleared because the compiler
             ;always assumes IRP is clear
     clrf   STATUS        ;                         0006h
             ; move the saved STATUS register into
             ; it's temporary location
     movwf  temp_STATUS   ;Save STATUS              0007h
             ; save the PCLATH and clear it
             ; the compiler assumes the PCLATH register is
             ; set up for PAGE 0 of ROM (address < 0x800 )
             ; so we have to clear just in case the micro was
             ; interrupted from an address greater than 0x7FF
     movf   PCLATH, W     ;                         0008h
     movwf  temp_PCLATH   ;Save PCLATH              0009h
     clrf   PCLATH        ;Clear PCLATH             000Ah
             ; the compiler will automatically insert a
             ; 'goto __INT;' here
             ; make sure to call the SaveContext() and RestoreContext()
             ; macros in the void __INT(void) function
#endasm
/* have the compiler start generating code after
 * the interrupt vector */
#pragma memory ROM [MAXROM - 0x0D]  @ 0x0D;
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
#endif /* __16C771_H */
