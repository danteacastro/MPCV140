#ifndef __MPC_H
#define __MPC_H
#define __12F629_H

/******************************************************************************
 *                                                                            *
 * Byte Craft Limited MPC Code Development System                             *
 *                                                                            *
 ******************************************************************************
 *                                                                            *
 * Header file information:                                                   *
 *                                                                            *
 * $ DeviceName:       PIC12F629 $                                            *
 * $ Manufacturer:     MICROCHIP $                                            *
 * $ Filename:         12F629.H $                                             *
 * $ HeaderVer:        2.02x $                                                *
 * $ Copyright:        2002 $                                                 *
 * $ Compiler:         MPC $                                                  *
 * $ CompilerVer:      1.40 $                                                 *
 *                                                                            *
 ******************************************************************************
 *                                                                            *
 * This code may be adapted for any purpose when used with the                *
 * Byte Craft Limited MPC Code Development System. No warranty                *
 * is given or implied as to its usability for any purpose.                   *
 *                                                                            *
 * (C) Copyright 2002 Byte Craft Limited                                      *
 * 421 King St.N., Waterloo, ON, Canada, N2J 4E4                              *
 * Phone: (519) 888-6911                                                      *
 * Fax  : (519) 746-6751                                                      *
 * Email: support@bytecraft.com                                               *
 * URL  : http://www.bytecraft.com                                            *
 *                                                                            *
 ******************************************************************************
 *                                                                            *
 * Revision History:                                                          *
 * ~~~~~~~~~~~~~~~~~                                                          *
 * $ V:1.00  BH  30/07/02 Initial version (Modified 12C672.h V1.07)         $ *
 * $ V:1.00a BH  30/07/02 Removed non-existant register definitions for A/D $ *
 * $ V:1.01  BH  01/08/02 Added '#pragma has <processor_name>'              $ *
 * $ V:1.95  BH  11/10/02 Added LOCAL                                       $ *
 * $ V:1.96a BH  03/02/03 Added ADRESL register definition                  $ *
 * $ V:1.96b BH  03/02/03 Modified bit 6/7 definitions for OPTION register  $ *
 * $ V:1.97  BH  07/02/03 Changed OSCCAL location from 0x8F to 0x90         $ *
 * $ V:1.98  BH  18/03/03 Added ALLBANKS macro for memory aliasing          $ *
 * $ V:1.99  BH  25/03/03 EECON1.RD > EECON1.EERD, EECON1.WR > EECON1.EEWR  $ *
 * $ V:2.00  BH  02/05/03 Added support for MPLAB ICD2                      $ *
 * $ V:2.01  BH  02/05/03 Corrected ROM and RAM size                        $ *
 * $ V:2.02  BH  04/07/03 Corrected configuration bits                      $ *
 * $ V:2.02a BH  04/07/03 Added EEIF, CMIF, and TMR1IF in PIR1 register     $ *
 * $ V:2.02x BH  04/07/03 Special build for MPC 1.40, see notes below       $ *
 *                                                                            *
 ******************************************************************************
 *                                                                            *
 * Notes:                                                                     *
 * ~~~~~~                                                                     *
 * Special Build Modifications:                                               *
 * - Removed #pragma has PIC12F629                                            *
 * - Removed LOCAL                                                            *
 *                                                                            *
 ******************************************************************************/


/* Processor core */
#pragma has PIC14; /* use 14 bit core instruction set */
// Not supported by MPC 1.40
//#pragma has PIC12F629;

/* Reset and Interrupt vectors */
#ifdef __ICD2__
   #pragma vector __RESET @ 0x0001;
#else
   #pragma vector __RESET @ 0x0000;
#endif /* __ICD2__ */

#pragma vector __INT   @ 0x0004;

/*ROM and RAM size/starting address*/
#ifdef __ICD2__
   #define ROMSIZE 0x300-1 /* reserve 1 word of ROM an the end for OSCCAL value */
                           /* and 256 words for ICD2 code */
#else
   #define ROMSIZE 0x400-1 /* reserve 1 word of ROM an the end for OSCCAL value */
#endif /* __ICD2__ */

#define ROMSTART 0x05
#pragma memory ROM [ROMSIZE - ROMSTART] @ ROMSTART; /* start program after reset vector */

// Macro to define registers that reside at multiple addresses
#define ALLBANKS(offset) offset,offset|0x80

#ifdef NOLONG  /* no 16 bit variables used */
#define B0START (0x20+8)
#else   /* Normal case */
#define B0START (0x20+20)
#endif /* NOLONG */

#ifdef __ICD2__
   #define B0SIZE 0x55-B0START
#else
   #define B0SIZE 0x60-B0START
#endif /* __ICD2__ */

#pragma memory RAM bank0 [B0SIZE] @ ALLBANKS(B0START);
// Not supported by MPC 1.40
//#pragma memory LOCAL [0] @  B0START+B0SIZE-1;

/* Additional Standard RAM/ROM Names */
#define RAMSIZE B0SIZE
#define RAMSTART B0START
/* - - - - - - - - - - - - - - - - - */

char temp_WImage   @ ALLBANKS(0x20);
char temp_STATUS   @ ALLBANKS(0x21);
char temp_PCLATH   @ ALLBANKS(0x22);
char temp_FSR      @ ALLBANKS(0x23);
char temp_FSRImage @ ALLBANKS(0x24);
char temp_WREG     @ ALLBANKS(0x25);
char __WImage      @ ALLBANKS(0x26);
char __FSRImage    @ ALLBANKS(0x27);

#ifndef NOLONG /* 16 bit variable are used */
  char temp_longAC_L @  ALLBANKS(0x28);
  char temp_longAC_H @  ALLBANKS(0x29);
  char temp_longIX_L @  ALLBANKS(0x2A);
  char temp_longIX_H @  ALLBANKS(0x2B);
  long __longAC      @  ALLBANKS(0x2C);
  char __longAC_L    @  ALLBANKS(0x2E);
  char __longAC_H    @  ALLBANKS(0x2F);
  long __longIX      @  ALLBANKS(0x30);
  char __longIX_L    @  ALLBANKS(0x32);
  char __longIX_H    @  ALLBANKS(0x33);
#endif

/* working (W) register*/
registerw WREG;

/*Special-purpose registers*/
#pragma portrw INDF   @ ALLBANKS(0x00); /* indirect file */

#pragma portrw TMR0   @ 0x01; /* timer 0 */

#pragma portrw PCL    @ ALLBANKS(0x02); /* program counter low */

#pragma portrw STATUS @ ALLBANKS(0x03); /* status register */
#define IRP    7 /* indirect register select */
#define RP1    6 /* register bank select */
#define RP0    5 /* register bank select */
#define TO_    4 /* time-out bit */
#define NOT_TO 4 /* time-out bit */
#define PD_    3 /* power-down */
#define NOT_PD 3 /* power-down */
#define Z      2 /* zero */
#define DC     1 /* digit carry/borrow */
#define C      0 /* carry/borrow */

#pragma portrw FSR    @ ALLBANKS(0x04); /* file select register */

#pragma portrw GPIO   @ 0x05; /* NOTE: GPIO is an analog input by default */

#pragma portrw PCLATH @ ALLBANKS(0x0A); /* program counter high latch */

#pragma portrw INTCON @ ALLBANKS(0x0B); /* interrupt configuration register */
#define GIE  7 /* global interrupt enable */
#define PEIE 6 /* peripheral interrupt enable bit */
#define T0IE 5 /* TMR0 overflow interrupt enable */
#define INTE 4 /* RB0/INT external interrupt enable */
#define GPIE 3 /* RB port change interrupt enable */
#define T0IF 2 /* TMR0 overflow interrupt flag */
#define INTF 1 /* RB0/INT external interrupt flag */
#define GPIF 0 /* RB port change interrup flag */

#pragma portrw PIR1 @ 0x0C; /* peripheral interrupt register 1 */
#define EEIF      7 /* EEPROM Write Operation Interrupt Flag */
#define ADIF      6 /* A/D converter interrupt flag bit */
#define CMIF      3 /* Comparator interrupt flag bit */
#define TMR1IF    0 /* Timer 1 Overflow Interrupt Flag */

#pragma portrw TMR1L @ 0x0E; /* LSB of 16-bit timer */
#pragma portrw TMR1H @ 0x0F; /* MSB of 16-bit timer */

#pragma portrw T1CON @ 0x10; /* Timer Control Register */
#define TMR1GE    6 /* Gate Enable Bit */
#define T1CKPS1   5 /* Input Clock Prescale Select */
#define T1CKPS0   4 /* Input Clock Prescale Select */
#define T1OSCEN   3 /* LP Oscillator Enable Bit */
#define T1SYNC    2 /* External Clock Input Sync Bit */
#define TMR1CS    1 /* Clock Source Select Bit */
#define TMR1ON    0 /* Timer 1 ON bit */

#pragma portrw CMCON @ 0x19;
#define COUT   6 /* Output Bit */
#define CINV   4 /* Output Inversion Bit */
#define CIS    3 /* Input Switch Bit */
#define CM2    2 /* Comparator Mode */
#define CM1    1 /* Comparator Mode */
#define CM0    0 /* Comparator Mode */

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
#define INTEDG           0b01000000 /* Interrupt Edge Select Bit */
#define GPPU             0b10000000 /* GPIO Pull-up Enable Bit */

/* these definitions can be used like this:
 * 'OPTION = INTEDG | GPPU | PSA | TMR0_4_WDT_2;' */

#pragma portrw TRIS   @ 0x85; /* tristate configuration register */

#pragma portrw PIE1 @ 0x8C; /* peripheral interrupt enable register */
#define ADIE 6 /* A/D converter interrupt enable bit */

#pragma portrw PCON @ 0x8E; /* power control register */
#define POR_ 1 /* power on reset status bit */

#pragma portrw WPU @ 0x95; /* Weak Pull-up Register */
#define WPU5   5
#define WPU4   4
#define WPU2   2
#define WPU1   1
#define WPU0   0

#pragma portrw IOCB @ 0x96; /* Interrupt-on-Change GPIO Register */
#define IOCB5  5
#define IOCB4  4
#define IOCB3  3
#define IOCB2  2
#define IOCB1  1
#define IOCB0  0

#pragma portrw VRCON @ 0x99; /* Voltage Reference Control Register */
#define VREN   7 /* Enable Bit */
#define VRR    5 /* Range Selection Bit */
#define VR3    3 /* Value Selection */
#define VR2    2 /* Value Selection */
#define VR1    1 /* Value Selection */
#define VR0    0 /* Value Selection */

#pragma portrw EEDATA @ 0x9A;

#pragma portrw EEADR @ 0x9B;

#pragma portrw EECON1 @ 0x9C;
#define WRERR  3 /* Error Flag */
#define WREN   2 /* Write Enable Bit */
#define EEWR   1 /* Write Control Bit */
#define EERD   0 /* Read Control Bit */

#pragma portrw EECON2 @ 0x9D;

/*Configuration bits*/
/*CP1 CP0 CP1 CP0 CP1 CP0 MCLRE CP1 CP0 PWRTE WDTE FOSC2 FOSC1 FOSC0*/
#define _CPD   0b00000100000000 /* Disable Memory Protection Bit     */
#define _CP    0b00000010000000 /* Disable Code Protection Bit       */
#define CPDALL 0b00000110000000 /* Disable Memory and Code Protection bits */
#define BODEN  0b00000001000000 /* Brown-out Detect Enable Bit       */
#define MCLRE  0b00000000100000 /* Master Clear Reset Enable Bit     */
#define _PWRTE 0b00000000010000 /* Power-up Timer Disable Bit        */
#define PWRTD  0b00000000010000 /* Power-up Timer Disable Bit        */
#define WDTE   0b00000000001000 /* Watchdog Timer Enable Bit         */

/*FOSC2:FOSC0  Oscillator Selection bits*/
#pragma portrw OSCCAL   @ 0x90; /* Internal RC oscillator calibration register */
#define EXTRCO 0b00000000000111 /* External with Clockout on OSC2    */
#define EXTRC  0b00000000000110 /* External with OSC2 as I/O         */
#define INTRCO 0b00000000000101 /* Internal with Clockout on OSC2    */
#define INTRC  0b00000000000100 /* Internal with OSC2 is I/O         */
#define HS     0b00000000000010 /* HS Oscillator                     */
#define XT     0b00000000000001 /* XT Oscillator                     */
#define LP     0b00000000000000 /* LP Oscillator                     */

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

#endif /* __MPC_H */

