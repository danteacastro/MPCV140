#ifndef __16C505_H
#define __16C505_H
/*
 * MPC Code Development System
 * Header file for PIC16C505
 * 
 *      16C505.H
 * 
 * (c) Copyright 1998      Byte Craft Limited
 * 421 King St.N., Waterloo, ON, Canada, N2J 4E4
 * 
 *      Nadji Abd-El-Kerim Gali-Ngothe
 * 
 * V1.03  AL 04/11/98 fixed memory directives
 * V1.04  AL 02/11/99 added __TRIS(), OPTION() and __OPTION() macros
 * V1.05  AL 03/11/99 modified __TRIS macro
 * V1.06  AL 12/11/99 modified to support RAM aliasing
 */

/* Processor core */
#pragma has PIC12;

/* Processor type */
#pragma has PIC16C505;

/* Reset and Interrupt vector */
#pragma vector __RESET @ 0x0000;

/* ROM and RAM size/starting address */
#define MAXROM 0x400 /* Total program memory space (1024 bytes) */
#define MAXRAM 0x48 /* Register Bank 0 file space (72 bytes) */
#pragma memory ROM [MAXROM - 0x05] @ 0x05;

/*Data Memory*/

#if defined(NOLONG)

/*      define NOLONG if no 16 bit variables are used
 *      bank0 goes from 0x8 to 0x1F
 *      2 bytes of unbanked ram and 0 bytes of banked ram
 *      are reserved for the compiler */

#define SPAD_RAM 0
#define SPAD_REG 2

#else /* NOLONG */

/*      bank0 goes from 0x8 to 0x1F
 *      6 bytes of unbanked ram and 0 bytes of banked ram
 *      are reserved for the compiler */

#define SPAD_RAM 0
#define SPAD_REG 6

#endif /* NOLONG */

#define REGSTART 0x8
#define B0START 0x10
#define B1START 0x30
#define B2START 0x50
#define B3START 0x70

#define REGSIZE 0x10 - REGSTART
#define B0SIZE  0x20 - B0START
#define B1SIZE  0x40 - B1START
#define B2SIZE  0x60 - B2START
#define B3SIZE  0x80 - B3START

#pragma memory RAM bank0 [B0SIZE-SPAD_RAM] @ B0START+SPAD_RAM;
#pragma memory RAM bank1 [B1SIZE] @ B1START;
#pragma memory RAM bank2 [B2SIZE] @ B2START;
#pragma memory RAM bank3 [B3SIZE] @ B3START;

#pragma memory RAM register [REGSIZE-SPAD_REG] @ REGSTART;

/* compiler scratch pad memory */
char __SPAD[SPAD_RAM+SPAD_REG] @ REGSTART+REGSIZE-SPAD_REG;

#if defined(NOLONG)

char __WImage       @ __SPAD[0]; /*__WImage, for internal use by MPC*/
char __FSRImage     @ __SPAD[1]; /*__FSRImage, for internal use by MPC*/

#else /* define NOLONG is no 16 bit variables are used */

char __WImage       @ __SPAD[0]; /*__WImage, for internal use by MPC*/
char __FSRImage     @ __SPAD[1]; /*__FSRImage, for internal use by MPC*/
long __longAC       @ __SPAD[2]; /*Used in long calculations*/
char __longAC_L     @ __SPAD[2]; /*lo byte*/
char __longAC_H     @ __SPAD[3]; /*hi byte*/
long __longIX       @ __SPAD[4]; /*Pseudo index register*/
char __longIX_L     @ __SPAD[4]; /*lo byte*/
char __longIX_H     @ __SPAD[5]; /*hi byte*/

#endif /* !defined(NOLONG) */

/* Working (W) register */
registerw WREG;

/* Special purpose register */
#pragma portrw INDF     @ 0x00;
#pragma portrw TMR0     @ 0x01; /* 8 bit real time clock counter */
#pragma portrw PCL      @ 0x02; /* lower 8 bits of program counter */
#pragma portrw STATUS   @ 0x03;
#pragma portrw FSR      @ 0x04;
#pragma portrw OSCCAL   @ 0x05;
#pragma portrw PORTB    @ 0x06;
#pragma portrw PORTC    @ 0x07;

/* STATUS register bits */
#define C     0 
#define DC    1
#define Z     2
#define PD_   3
#define TO_   4
#define PA0   5
/* bit 6 is not implemented */
#define RBWUF 7

/* Option register bits */
#define PS0    0
#define PS1    1
#define PS2    2
#define PSA    3
#define T0SE   4
#define T0CS   5
#define RBPU_  6
#define RBWU_  7

/* OSCCAL register bits */
/* bit 0 and 1 ar not defined */
#define CAL0    2
#define CAL1    3
#define CAL2    4
#define CAL3    5
#define CAL4    6
#define CAL5    7

/* Port B register bits patter */
#define RB0     0
#define RB1     1
#define RB2     2
#define RB3     3
#define RC4     4
#define RC5     5
/* bit 6 and 7 are not defined */

/* Port C register bits patter */
#define RC0     0
#define RC1     1
#define RC2     2
#define RC3     3
#define RC4     4
#define RC5     5
/* bit 6 and 7 are not defined */

/* TRIS macro for accessing TRISx registers */
#define TRIS(port) #asm( dw port)
#define __TRIS(var,port) { WREG=var; TRIS(port); }

/* Macros for accessing OPTION register */
#define OPTION() #asm ( dw 0x02 );
#define __OPTION(value) { WREG=value; OPTION(); }

#endif /* __16C505_H */
