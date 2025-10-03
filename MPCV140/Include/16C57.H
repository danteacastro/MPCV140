#ifndef __16C57_H
#define __16C57_H
/*
        MPC Code Development System
        Header file for PIC16C57

                        16C57.H

        (c) Copyright 1995,96   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

V1.13  SAK May  3,1996  Added support for old register names.
V1.14  AL December 24,1997 PAx paging bits are cleared at reset
V1.15  AL 02/99 Named RAM banks
V1.16  AL 03/11/99 Modified __TRIS macro
*/

// Processor core
#pragma has PIC12;

// Processor type
#pragma has PIC16C57;

// Reset Vector
#pragma vector __RESET @ 0; /* PAx paging bits must be cleared at reset */
#pragma memory ROM[1] @ 0x7ff;
#asm( clrf 3);

// ROM and RAM size/starting address
#define MAXROM 0x800-1 // Total program memory space   ( 2K words)
#define MAXRAM 0x10    // File register space 0x00-0x0F (16 bytes)
#define MAXB0  0x20    // File register space Bank 0    (16 bytes)
#define MAXB1  0x40    // File regsiter space Bank 1    (16 bytes)
#define MAXB2  0x60    // File register space Bank 2    (16 bytes)
#define MAXB3  0x80    // File register space Bank 3    (16 bytes)
#pragma memory ROM [MAXROM - 0x01] @ 0x01;
#pragma memory RAM bank0 [MAXRAM - 0x09] @ 0x09;
#pragma memory RAM bank1 [MAXB0  - 0x10] @ 0x10;
#pragma memory RAM bank2 [MAXB1  - 0x30] @ 0x30;
#pragma memory RAM bank3 [MAXB2  - 0x50] @ 0x50;
#pragma memory RAM bank4 [MAXB3  - 0x70] @ 0x70;

// Working (W) register
registerw WREG;

// Special-purpose registers
#pragma portrw INDF      @ 0x00;
#pragma portrw TMR0      @ 0x01;
#define RTCC   TMR0  // old name
#pragma portrw PCL       @ 0x02;
#define PC     PCL   // old name
#pragma portrw STATUS    @ 0x03;
#pragma portrw FSR       @ 0x04;
#pragma portrw PORTA     @ 0x05;
#pragma portrw PORTB     @ 0x06;

#pragma portrw PORTC     @ 0x07;

// __WImage for internal use by MPC
char __WImage  @ 0x08;

// STATUS register bits
#define  C   0
#define  DC  1
#define  Z   2
#define  PD_ 3
#define  TO_ 4
#define  PA0 5
#define  PA1 6
#define  PA2 7

// OPTION register bits
#define  PS0  0
#define  PS1  1
#define  PS2  2
#define  PSA  3
#define  T0SE 4
#define  RTE  4 // old name
#define  T0CS 5
#define  RTS  5 // old name

// TRIS macro for accessing TRISx registers
#define TRIS(port) #asm( dw port)
#define __TRIS(var,port) { WREG=var; TRIS(port); }

// Macros for accessing OPTION register
#define OPTION() #asm ( dw 0x02 );
#define __OPTION(value) { WREG=value; OPTION(); }


#endif
