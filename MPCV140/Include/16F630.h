#ifndef __16F630_H

#define __16F630_H

/******************************************************************************
 *                                                                            *
 * Byte Craft Limited MPC Code Development System                             *
 *                                                                            *
 ******************************************************************************
 *                                                                            *
 * Header file information:                                                   *
 *                                                                            *
 * $ DeviceName:       PIC16F630 $                                            *
 * $ Manufacturer:     MICROCHIP $                                            *
 * $ Filename:         16F630.H $                                             *
 * $ HeaderVer:        1.00x  $                                               *
 * $ Copyright:        2003 $                                                 *
 * $ Compiler:         MPC $                                                  *
 * $ CompilerVer:      1.40 $                                                 *
 *                                                                            *
 ******************************************************************************
 *                                                                            *
 * This code may be adapted for any purpose when used with the                *
 * Byte Craft Limited MPC Code Development System. No warranty                *
 * is given or implied as to its usability for any purpose.                   *
 *                                                                            *
 * (C) Copyright 2003 Byte Craft Limited                                      *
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
 *   VERSION INI DD/MM/YY COMMENT                                             *
 * $ V:1.00b BH  21/04/03 Initial Version                                   $ *
 * $ V:1.00x SC  01/12/03 Special version for MPC 1.40                      $ *
 *                                                                            *
 ******************************************************************************
 *                                                                            *
 * Notes:                                                                     *
 * ~~~~~~                                                                     *
 * - Same as 16F676 except withOUT A/D Converter                              *
 * - EECON1.WR --> EECON1.EEWR and EECON1.RD --> EECON1.EERD                  *
 *                                                                            *
 ******************************************************************************/


/* Processor core */
#pragma has PIC14; /* use 14 bit core instruction set */

/* Processor Type */
//#pragma has PIC16F630;

/* Reset and Interrupt vectors */
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x0004;

/* Data Memory */
// Macros to define registers that are unbanked and aliased memory
#define ALLBANKS(offset) offset,offset|0x80

#define B0START 0x20

#ifdef NOLONG
   #define B0SIZE  (0x57 - B0START)
#else
   #define B0SIZE  (0x50 - B0START)
#endif

#pragma memory RAM bank0 [B0SIZE] @ ALLBANKS(B0START);

//The following declaration is not compatible with MPC 1.40
//#pragma memory LOCAL [0] @ B0START + B0SIZE - 1;

// Program Memory
#define ROMSIZE   0x03FF
#define ROMSTART  0x0005

#pragma memory ROM [ROMSIZE] @ ROMSTART;

char temp_WREG     @ ALLBANKS(0x50);
char __WImage      @ ALLBANKS(0x51);
char temp_WImage   @ ALLBANKS(0x52);
char temp_STATUS   @ ALLBANKS(0x53);
char temp_PCLATH   @ ALLBANKS(0x54);
char temp_FSR      @ ALLBANKS(0x55);
char __FSRImage    @ ALLBANKS(0x56);
char temp_FSRImage @ ALLBANKS(0x57);

#ifndef NOLONG
  long __longAC      @  ALLBANKS(0x58);
  char __longAC_L    @  ALLBANKS(0x58);
  char __longAC_H    @  ALLBANKS(0x59);
  long __longIX      @  ALLBANKS(0x5A);
  char __longIX_L    @  ALLBANKS(0x5A);
  char __longIX_H    @  ALLBANKS(0x5B);
  char temp_longAC_L @  ALLBANKS(0x5C);
  char temp_longAC_H @  ALLBANKS(0x5D);
  char temp_longIX_L @  ALLBANKS(0x5E);
  char temp_longIX_H @  ALLBANKS(0x5F);
#endif

// Working (W) register
registerw  WREG;

/* Special Function Registers */

#pragma portrw INDF        @ ALLBANKS(0x0000);

#pragma portrw TMR0        @ 0x0001;

#pragma portrw PCL         @ ALLBANKS(0x0002);

#pragma portrw STATUS      @ ALLBANKS(0x0003);
#define IRP             0x0007
#define RP1             0x0006
#define RP0             0x0005
#define NOT_TO          0x0004
#define NOT_PD          0x0003
#define Z               0x0002
#define DC              0x0001
#define C               0x0000

#pragma portrw FSR         @ ALLBANKS(0x0004);

#pragma portrw PORTA       @ 0x0005;

#pragma portrw PORTC       @ 0x0007;

#pragma portrw PCLATH      @ ALLBANKS(0x000A);

#pragma portrw INTCON      @ ALLBANKS(0x000B);
#define GIE             0x0007
#define PEIE            0x0006
#define T0IE            0x0005
#define INTE            0x0004
#define GPIE            0x0003
#define T0IF            0x0002
#define INTF            0x0001
#define GPIF            0x0000


#pragma portrw PIR1        @ 0x000C;
#define EEIF            0x0007
#define ADIF            0x0006
#define CMIF            0x0003
#define T1IF            0x0000
#define TMR1IF          0x0000


#pragma portrw TMR1L       @ 0x000E;

#pragma portrw TMR1H       @ 0x000F;

#pragma portrw T1CON       @ 0x0010;
#define TMR1GE          0x0006
#define T1CKPS1         0x0005
#define T1CKPS0         0x0004
#define T1OSCEN         0x0003
#define NOT_T1SYNC      0x0002
#define TMR1CS          0x0001
#define TMR1ON          0x0000

#pragma portrw CMCON       @ 0x0019;
#define COUT            0x0006
#define CINV            0x0004
#define CIS             0x0003
#define CM2             0x0002
#define CM1             0x0001
#define CM0             0x0000

/*
#pragma portrw ADRESH      @ 0x001E;

#pragma portrw ADCON0      @ 0x001F;
#define ADFM            0x0007
#define VCFG            0x0006
#define CHS1            0x0003
#define CHS0            0x0002
#define GO              0x0001
#define NOT_DONE        0x0001
#define GO_DONE         0x0001
#define ADON            0x0000
*/ //There is no A/D on the 16F630 chip - the 16F676 is the same chip but with A/D

#pragma portrw OPTION_REG	@ 0x0081;
#define INTEDG          0x0006
#define T0CS            0x0005
#define T0SE            0x0004
#define PSA             0x0003
#define PS2             0x0002
#define PS1             0x0001
#define PS0             0x0000

#pragma portrw OPTION    	@ 0x0081;

#pragma portrw TRISA       @ 0x0085;

#pragma portrw TRISC       @ 0x0087;

#pragma portrw PIE1        @ 0x008C;
#define EEIE            0x0007
//#define ADIE            0x0006
#define CMIE            0x0003
#define T1IE            0x0000
#define TMR1IE          0x0000

#pragma portrw PCON        @ 0x008E;
#define NOT_POR         0x0001
#define NOT_BOD         0x0000

#pragma portrw OSCCAL      @ 0x0090;
#define CAL5            0x0007
#define CAL4            0x0006
#define CAL3            0x0005
#define CAL2            0x0004
#define CAL1            0x0003
#define CAL0            0x0002

/*
#pragma portrw ANSEL       @ 0x0091;
#define ANS7            0x0007
#define ANS6            0x0006
#define ANS5            0x0005
#define ANS4            0x0004
#define ANS3            0x0003
#define ANS2            0x0002
#define ANS1            0x0001
#define ANS0            0x0000
*/

#pragma portrw WPU         @ 0x0095;

#pragma portrw WPUA        @ 0x0095;

#pragma portrw IOC         @ 0x0096;

#pragma portrw IOCA        @ 0x0096;

#pragma portrw VRCON       @ 0x0099;
#define VREN            0x0007
#define VRR             0x0005
#define VR3             0x0003
#define VR2             0x0002
#define VR1             0x0001
#define VR0             0x0000

#pragma portrw EEDATA      @ 0x009A;

#pragma portrw EEADR       @ 0x009B;

#pragma portrw EECON1      @ 0x009C;
#define WRERR           0x0003
#define WREN            0x0002
#define EEWR            0x0001
#define EERD            0x0000

#pragma portrw EECON2      @ 0x009D;

/*
#pragma portrw ADRESL      @ 0x009E;

#pragma portrw ADCON1      @ 0x009F;
#define ADCS2           0x0006
#define ADCS1           0x0005
#define ADCS0           0x0004
*/

/*Configuration bits*/
// Bits 12, 13 are reserved for calibration values maintained by programming tools
// Bits 9 - 11 are unimplemented
#define CPD    0b00000100000000 /* Data Code Protection Disable bit  */
#define CP     0b00000010000000 /* Code Protection Disable bit       */
#define BODEN  0b00000001000000 /* Brown-out detect enable bit       */
#define MCLRE  0b00000000100000 /* Master Clear Reset Enable bit     */
#define PWRTD  0b00000000010000 /* Power-up Timer Disable bit        */
#define WDTE   0b00000000001000 /* Watchdog Timer Enable bit         */

/*FOSC2:FOSC0  Oscillator Selection bits*/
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
        movwf  temp_WREG     ;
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
        movwf  temp_WREG     ;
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

#endif /* __16F676_H  */

