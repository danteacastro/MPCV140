#ifndef __16C55_H
#define __16C55_H
/*
        MPC Code Development System
        Header file for PIC16C55

                        16C55.H

        (c) Copyright 1995,96   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

V1.13  SAK May  3,1996  Added support for old register names.
V1.14  AL December 24,1997 PAx paging bits are cleared at reset
V1.15  AL 03/11/99 Modified __TRIS macro
*/

/* Processor core */
#pragma has PIC12;

/* Processor type */
#pragma has PIC16C55;

/* Reset vector */
#pragma vector __RESET @ 0x000; /* PAx paging bits must be cleared at reset */
#pragma memory ROM[1] @ 0x1ff;
#asm( clrf 3);

/* ROM and RAM size/starting address */
#define MAXROM 0x200-1   // Total program memory space (512 words)
#define MAXRAM 0x20    // Total file register space  ( 32 bytes)
#pragma memory ROM [MAXROM - 0x01] @ 0x01;
#pragma memory RAM [MAXRAM - 0x09] @ 0x09;

/* working (W) register */
registerw WREG;

/* Special-purpose registers */
#pragma portrw INDF   @ 0x00; /* indirect file */
#pragma portrw TMR0   @ 0x01; /* 8-bit real-time clock/counter */
#pragma portrw PCL    @ 0x02; /* low order 8 bits of program counter */
#pragma portrw STATUS @ 0x03; /* status register */
#define C   0 /* carry/borrow bit */
#define DC  1 /* digit carry/borrow bit */
#define Z   2 /* zero bit */
#define PD_ 3 /* power-down bit */
#define TO_ 4 /* time-out bit */
#pragma portrw FSR    @ 0x04; /* file select regiser */
#pragma portrw PORTA  @ 0x05; /* PORTA data register */
#pragma portrw PORTB  @ 0x06; /* PORTB data register */
#pragma portrw PORTC  @ 0x07; /* PORTC data register */

/* __WImage for internal use by MPC */
char __WImage @ 0x08;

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

/* TRIS macro for accessing TRISx registers */
#define TRIS(port) #asm( dw port)
#define __TRIS(var,port) { WREG=var; TRIS(port); }

/* Macros for accessing OPTION register */
#define OPTION() #asm ( dw 0x02 );
#define __OPTION(value) { WREG=value; OPTION(); }

#endif /* __16C55_H */
