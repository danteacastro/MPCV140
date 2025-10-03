#ifndef __12CE674_H
#define __12CE674_H
/*
 *        MPC Code Development System
 *        Header file for PIC12CE674
 *                        12CE674.H
 *        (c) Copyright 1997   Byte Craft Limited
 *        421 King St.N., Waterloo, ON, Canada, N2J 4E4
 *
 * V1.00b AL  17/07/97  Initial version
 * V1.01b AL  06/08/97  Added internal RC oscillator setup
 *                      Changed last ROM location from 0x3FF to 0x3FE
 * V1.02  AL  07/04/98  Added SaveContext/RestoreContext macros
 * V1.03  AL  07/04/98  Changed MAXROM from 1027 to 1023 words
 * V1.04  AL  13/10/98  Fixed GPIO port definition
 * V1.05  AL  15/12/98  Added '#pragma has NOBANK707F' and named RAM banks
 * V1.06  AL  09/08/99  Redefined the location of __longAC and __longIX
 */

/* Processor core */
#pragma has PIC14; /* use 14 bit core instruction set */

/* Procssor type */
#pragma has NOBANK707F; /* let compiler know about un-banked RAM from 0x70-0x7F */

/* Reset and Interrupt vectors */
#pragma vector __RESET @ 0x0000; /* the device starts execution at 0x0000 */
/* this pragma directive will have the compiler place
 * 'goto __INT;' at the interrupt vector if you
 * have a function named __INT */
#pragma vector __INT   @ 0x0004;

/*ROM and RAM size/starting address*/
#define MAXROM 0x800-1 /* reserve 1 word of ROM an the end for OSCCAL value */
#pragma memory ROM [MAXROM - 0x5] @ 0x5; /* start program after reset vector */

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
#define B0SIZE 0x70-B0START
#define B1SIZE 0xC0-B1START
#define NOBANKSTART 0x70,0xF0
#pragma memory RAM register [NOBANKSIZE] @ NOBANKSTART;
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
 * |<>--------------------<-->| 
 *  ^-- temp_WImage       ^-- temp_WREG           
 *      temp_STATUS           __WImage                
 *      temp_FSRImage         __FSRImage              
 *      temp_FSR              __longIX (2 bytes)      
 *      temp_PCLATH           __longAC (2 bytes)      
 *      temp_longIX (2 bytes)
 *      temp_longAC (2 bytes)
 */
char temp_WREG     @ 0x7F,0xFF;   
char __WImage      @ 0x7E,0xFE; 
char __FSRImage    @ 0x7D,0xFD; 
char temp_WImage   @ 0x20; 
char temp_STATUS   @ 0x21; 
char temp_PCLATH   @ 0x22; 
char temp_FSR      @ 0x23; 
char temp_FSRImage @ 0x24; 
#ifndef NOLONG /* 16 bit variable are used */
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

/* working (W) register*/
registerw WREG;

/*Special-purpose registers*/
#pragma portrw INDF   @ 0x00,0x80; /* indirect file */
#pragma portrw TMR0   @ 0x01; /* timer 0 */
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
#pragma portrw FSR    @ 0x04,0x84; /* file select register */
#pragma portrw GPIO   @ 0x05; /* NOTE: GPIO is an analog input by default */
#define SCL 7 /* EEPROM clock GPIO.SCL*/
#define SDA 6 /* EEPROM data  GPIO.SDA*/
#pragma portrw TRIS   @ 0x85; /* tristate configuration register */
#pragma portrw PCLATH @ 0x0A,0x8A; /* program counter high latch */

/* OPTION register bits */
#pragma portrw OPTION @ 0x81; /* option register */
#define PS0              0b00000001 /* prescaler reate select bit */
#define PS1              0b00000010 /* prescaler reate select bit */
#define PS2              0b00000100 /* prescaler reate select bit */
#define TMR0_2_WDT_1     0b00000000 /* timer0 1:2 WDT 1:1 */
#define TMR0_4_WDT_2     0b00000001 /* timer0 1:4 WDT 1:2 */
#define TMR0_8_WDT_4     0b00000010 /* timer0 1:8 WDT 1:4 */
#define TMR0_16_WDT_8    0b00000011 /* timer0 1:16 WDT 1:8 */
#define TMR0_32_WDT_16   0b00000100 /* timer0 1:32 WDT 1:16 */
#define TMR0_64_WDT_32   0b00000101 /* timer0 1:64 WDT 1:32 */
#define TMR0_128_WDT_64  0b00000110 /* timer0 1:128 WDT 1:64 */
#define TMR0_256_WDT_128 0b00000111 /* timer0 1:256 WDT 1:128 */
#define PSA              0b00001000 /* prescaler assignment bit */
#define T0SE             0b00010000 /* timer0 source edge select bit */
#define T0CS             0b00100000 /* timer0 clock source select bit */
#define DISABLE_GPUP     0b01000000 /* disable weak pull-ups */
#define DISABLE_GPWU     0b10000000 /* disable wake-up on pin change */
/* these definitions can be used like this:
 * 'OPTION = DISABLE_GPUP | DISABLE_GPWU | PSA | TMR0_4_WDT_2;' */

#pragma portrw INTCON @ 0x0B,0x8B; /* interrupt configuration register */
#define GPIF 0 /* RB port change interrup flag */
#define INTF 1 /* RB0/INT external interrupt flag */
#define T0IF 2 /* TMR0 overflow interrupt flag */
#define GPIE 3 /* RB port change interrupt enable */
#define INTE 4 /* RB0/INT external interrupt enable */
#define T0IE 5 /* TMR0 overflow interrupt enable */
#define PEIE 6 /* peripheral interrupt enable bit */
#define GIE  7 /* global interrupt enable */
#pragma portrw PIR1 @ 0x0C; /* peripheral interrupt register 1 */
#define ADIF 6 /* A/D converter interrupt flag bit */
#pragma portrw  ADRES   @ 0x1E; /* A/D result register */
#pragma portrw ADCON0 @ 0x1F; /* A/D control register 0 */
#define ADON  0 /* A/D on bit */
#define GO    2 /* A/D conversion status bit */
#define DONE_ 2 /* A/D conversion status bit */
#define CHS0  3 /* analog channel select bit */
#define CHS1  4 /* analog channel select bit */
#define ADCS0 6 /* A/D conversion clock select bit */
#define ADCS1 7 /* A/D conversion clock select bit */
#pragma portrw  ADCON1  @ 0x9F; /* NOTE: set these bits to enable GPIO digital inputs */
#define PCFG0 0 /* A/D port configuration control bits */
#define PCFG1 1 /* A/D port configuration control bits */
#define PCFG2 2 /* A/D port configuration control bits */
#pragma portrw PIE1 @ 0x8C; /* peripheral interrupt enable register */
#define ADIE 6 /* A/D converter interrupt enable bit */
#pragma portrw PCON @ 0x8E; /* power control register */
#define POR_ 1 /* power on reset status bit */

/*Configuration bits*/
/*CP1 CP0 CP1 CP0 CP1 CP0 MCLRE CP1 CP0 PWRTE WDTE FOSC2 FOSC1 FOSC0*/
#define CPOFF  0b11111101100000 /*no code protection*/
#define CP400  0b10101001000000 /*protect 400h-7FFh*/
#define CP200  0b01010100100000 /*protect 200h-7FFh*/
#define CPALL  0b00000000000000 /*protect 000h-7FFh*/
#define MCLRE  0b00000010000000 /*Master Clear Reset Enable bit*/
#define PWRTD  0b00000000010000 /*Power-up Timer Disable bit*/
#define WDTE   0b00000000001000 /*Watchdog Timer Enable bit*/
/*FOSC2:FOSC0  Oscillator Selection bits*/
#define EXTRCO 0b00000000000111 /*External with Clockout on OSC2*/
#define EXTRC  0b00000000000110 /*External with OSC2 as I/O*/
#define INTRCO 0b00000000000101 /*Internal with Clockout on OSC2*/
#define INTRC  0b00000000000100 /*Internal with OSC2 is I/O*/
#define HS     0b00000000000010 /*HS Oscillator*/
#define XT     0b00000000000001 /*XT Oscillator*/
#define LP     0b00000000000000 /*LP Oscillator*/
#pragma portrw OSCCAL   @ 0x8F; /* internal RC oscillator calibration register */
/* an 'RETLW <calibration value>' is pre-programmed into the device at 0x3FF
 * this function prototype will allow the user to retrieve this value by
 * calling this function */
int get_OSCCAL_value(void) @ 0x3FF;

/*for internal RC oscillator operation*/
/*write the calibration value to OSCCAL*/
/*
 * #pragma __CONFIG @ 0x2007 = INTRC | CPALL | PWRTD;
 * void __STARTUP(void)
 * {
 *     OSCCAL=get_OSCCAL_value();
 * }
 */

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
                ;RP0 must be cleared because the temp_XXX 
                ;variables are location in bank 0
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
                ;RP0 must be cleared because the temp_XXX 
                ;variables are location in bank 0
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
#endif /*__12CE674_H*/
