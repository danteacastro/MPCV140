#ifndef __12C509_H
#define __12C509_H
/*
        MPC Code Development System
        Header file for PIC12C509
               12C509.H
        (c) Copyright 1996   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

V1.00  SAK  June 20,1996    Initial version
V1.01  WB   Jan 15,1997     Changed __RESET to 0
V1.02  AL   July 30,1997    
   Changed ROM pragma declaration from 0x000-0x3FF to 0x001-0x3FE
   Added startup initialization of OSCCAL register
V1.03  AL   August 20,1997  
   Corrected second ram bank declaration
      from  #pragam memory RAM [0x0F] @ 0x20;   
      to    #pragam memory RAM [0x0F] @ 0x30;   
   Added bit definitions for the configuration word
V1.04  AL 02/03/98    fixed second RAM bank declaration
V1.05  AL 03/11/99 Modified __TRIS and __OPTION macros
*/

/* Processor core */
#pragma has PIC12;

/* Processor type */
#pragma has PIC12C509;

/* Reset vector */
#pragma vector __RESET @ 0x0000;

/* ROM and RAM size/starting address */
#define MAXROM 0x400-1 /* reserve one word at the end of ROM for OSCCAL value */
#define MAXRAM 0x20
#pragma memory ROM [MAXROM - 0x01] @ 0x01; /* start program after reset vector */
#pragma memory RAM [MAXRAM - 0x08] @ 0x08;
#pragma memory RAM [0x10] @ 0x30;

/* working (W) register */
registerw WREG;

/* Special-purpose registers */
#pragma portrw INDF @ 0x00; /* indirect file */
#pragma portrw TMR0 @ 0x01; /* 8-bit real-time clock/counter */
#pragma portrw PCL  @ 0x02; /* low order 8 bits of program counter */
#pragma portrw STATUS @ 0x03; /* status register */
#define C     0 /* carry/borrow bit */
#define DC    1 /* digit carry/borrow bit */
#define Z     2 /* zero bit */
#define PD_   3 /* power-down bit */
#define TO_   4 /* time-out bit */
#define PA0   5 /* program page select */
#define GPWUF 7 /* GPIO reset bit */
#pragma portrw FSR      @ 0x04; /* file select regiser */
#pragma portrw OSCCAL   @ 0x05; /* internal RC oscillator calibration */
#pragma portrw GPIO     @ 0x06; /* general purpose IO data register */

/* __WImage for internal use by MPC */
char __WImage @ 0x07;

/* OPTION register bits */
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
 * '__OPTION(DISABLE_GPUP | DISABLE_GPWU | PSA | TMR0_4_WDT_2);' */

/* configuration word */
#define CONFIG 0x0FFF
#define MCLRE 0b10000
#define CP    0b01000
#define WDTE  0b00100
#define EXTRC 0b00011
#define INTRC 0b00010
#define XT    0b00001
#define LP    0b00000
/* these definitions can be used like this
 * #pragma __CONFIG @ CONFIG = INTRC | WDTE | CP; */

/* TRIS macro for accessing TRISx registers */
#define TRIS(port) #asm( dw port)
#define __TRIS(var,port) { WREG=var; TRIS(port); }

/* Macros for accessing OPTION register */
#define OPTION()        #asm ( dw 0x02 )
#define __OPTION(value) { WREG=value; OPTION(); }

/*
 * the __STARTUP function can be used to
 * configure the internal RC oscillator
 * 
 * void __STARTUP(void)
 * {
 *      OSCCAL=WREG;
 * }
 */
#endif /* __12C509_H */
