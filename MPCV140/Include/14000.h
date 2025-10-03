#ifndef __14000_H
#define __14000_H
/*
        MPC Code Development System
        Header file for PIC14000        V1.13

                        14000.H

        (c) Copyright 1995   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Sherif Abdel-Kader

Revision History
----------------
V1.13  SAK  June 21,1996   Added SaveContext macro
*/

// Processor core
#pragma has PIC14;

// Procssor type
#pragma has PIC14000;

// Reset and Interrupt vectors
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x000B;

#define MAXB0   0x80     // Register file Bank 0 space (128 words)
#define MAXB1   0x100    // Register file Bank 1 space (128 words)
#ifdef NOLONG
#pragma memory RAM [MAXB0  - 0x28]  @ 0x28;
#else
#pragma memory RAM [MAXB0  - 0x30]  @ 0x30;
#endif
#pragma memory RAM [MAXB1  - 0xA1]  @ 0xA1;

char temp_WREG     @ 0x20;  // 0xA0 also saved for it
char __WImage      @ 0x21;
char temp_WImage   @ 0x22;
char temp_STATUS   @ 0x23;
char temp_PCLATH   @ 0x24;
char temp_FSR      @ 0x25;
char __FSRImage    @ 0x26;
char temp_FSRImage @ 0x27;

#ifndef NOLONG
  long __longAC      @  0x28;
  char __longAC_L    @  0x28;
  char __longAC_H    @  0x29;
  long __longIX      @  0x2A;
  char __longIX_L    @  0x2A;
  char __longIX_H    @  0x2B;
  char temp_longAC_L @  0x2C;
  char temp_longAC_H @  0x2D;
  char temp_longIX_L @  0x2E;
  char temp_longIX_H @  0x2F;
#endif

// Save context when handling interrupts
#asm
     org  4
     movwf  temp_WREG   ;goes to 0x20 or 0xA0     0004h
     swapf  03,W        ;                         0005h
     bcf    03,5        ;Bank 0                   0006h
     movwf  temp_STATUS ;Save STATUS              0007h
     movf   0x0A, W     ;                         0008h
     movwf  temp_PCLATH ;Save PCLATH              0009h
     clrf   0x0A        ; Clear PCLATH            000Ah
#endasm

#define MAXROM  0x1000   // Total program memory space ( 4K words)
#pragma memory ROM [MAXROM - 0x0D]  @ 0x0D;

// Working (W) register
registerw  WREG;

// Special-purpose Registers, Bank 0
#pragma portrw INDF       @ 0x00;
#pragma portrw TMR0       @ 0x01;
#pragma portrw PCL        @ 0x02;
#pragma portrw STATUS     @ 0x03;
#pragma portrw FSR        @ 0x04;
#pragma portrw PORTA      @ 0x05;
#pragma portrw PORTC      @ 0x07;
#pragma portrw PORTD      @ 0x08;
#pragma portrw PCLATH     @ 0x0A;
#pragma portrw INTCON     @ 0x0B;
#pragma portrw PIR1       @ 0x0C;
#pragma portrw ADTMRL     @ 0x0E;
#pragma portrw ADTMRH     @ 0x0F;
#pragma portrw I2CBUF     @ 0x13;
#pragma portrw I2CCON     @ 0x14;
#pragma portrw ADCAPL     @ 0x15;
#pragma portrw ADCAPH     @ 0x16;
#pragma portrw ADCON0     @ 0x1F;

// Special-purpose Registers, Bank 1
#pragma portrw OPTION     @ 0x81;
#pragma portrw TRISA      @ 0x85;
#pragma portrw TRISC      @ 0x87;
#pragma portrw TRISD      @ 0x88;
#pragma portrw PIE1       @ 0x8C;
#pragma portrw PCON       @ 0x8E;
#pragma portrw SLPCON     @ 0x8F;
#pragma portrw I2CADD     @ 0x93;
#pragma portrw I2CSTAT    @ 0x94;
#pragma portrw LDACA      @ 0x9B;
#pragma portrw LDACB      @ 0x9C;
#pragma portrw CHGCON     @ 0x9D;
#pragma portrw MISC       @ 0x9E;
#pragma portrw ADCON1     @ 0x9F;


// STATUS register bits
   #define C             0
   #define DC            1
   #define Z             2
   #define PD            3
   #define TO            4
   #define RP0           5
   #define RP1           6
   #define IRP           7

// PORTA register bits, special pins
   #define AN0           0
   #define AN1           1
   #define AN2           2
   #define AN3           3

// PORTC register bits, special pins
   #define _LDACA        0
   #define CMPA          1
   #define T0CKI         3
   #define SCLA          6
   #define SDAA          7

// PORTD register bits, special pins
   #define SCLB          0
   #define SDAB          1
   #define CMPB          2
   #define _LDACB        3
   #define AN4           4
   #define AN5           5
   #define AN6           6
   #define AN7           7

// INTCON register bits
   #define T0IF          2
   #define T0IE          5
   #define PEIE          6
   #define GIE           7

// PIR1 register bits
   #define OVFIF         0
   #define ADCIF         1
   #define RCIF          2
   #define I2CIF         3
   #define PBIF          4
   #define WUIF          7

// I2CCON register bits
   #define I2CM0         0
   #define I2CM1         1
   #define I2CM2         2
   #define I2CM3         3
   #define CKP           4
   #define I2CEN         5
   #define I2COV         6
   #define WCOL          7

// ADCON0 register bits
   #define ADZERO        0
   #define ADRST         1
   #define AMUXOE        2
   #define ADCS0         4
   #define ADCS1         5
   #define ADCS2         6
   #define ADCS3         7

// OPTION register bits
   #define PS0           0
   #define PS1           1
   #define PS2           2
   #define PSA           3
   #define T0SE          4
   #define T0CS          5
   #define RCPU_         7

// PIE1 register bits
   #define OVFIE         0
   #define ADCIE         1
   #define RCIE          2
   #define I2CIE         3
   #define PBIE          4
   #define WUIE          7

// PCON register bits
   #define LVD_          0
   #define POR_          1

// SLPCON register bits
   #define ADOFF         0
   #define TEMPOFF       1
   #define CWUOFF        2
   #define OSCOFF        3
   #define BIASOFF       4
   #define REFOFF        5
   #define HIBEN         7

// I2CSTAT register bits
   #define BF            0
   #define UA            1
   #define R             2
   #define W_            2
   #define S             3
   #define P             4
   #define D             5
   #define A_            5

// LDACA register bits
   #define LDASEL0       0
   #define LDASEL1       1
   #define LDASEL2       2
   #define LDASEL3       3
   #define LDASEL4       4
   #define LDASEL5       5
   #define LDASEL6       6
   #define LDASEL7       7
 
// LDACB register bits
   #define LDBSEL0       0
   #define LDBSEL1       1
   #define LDBSEL2       2
   #define LDBSEL3       3
   #define LDBSEL4       4
   #define LDBSEL5       5
   #define LDBSEL6       6
   #define LDBSEL7       7

// CHGON register bits
   #define CPOLA         0
   #define CCAEN         1
   #define CCOMPA        2
   #define CPOLB         4
   #define CCBEN         5
   #define CCOMPB        6

// MISC register bits
   #define OSC1          0
   #define OSC2          1
   #define INCLKEN       2
   #define SMBUS         3
   #define I2CSEL        4
   #define SPGNDA        5
   #define SPGNDB        6
   #define SMHOG         7

// ADCON1 register bits
   #define ACFG0         0
   #define ACFG1         1
   #define ACFG2         2
   #define ACFG3         3
   #define ADDAC0        4
   #define ADDAC1        5
   #define ADDAC2        6
   #define ADDAC3        7

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

#ifdef NOLONG
#asm
     MACRO PUSH
        movf   __WImage,W  ;
        movwf  temp_WImage ;Save __WImage
        movf   0x04,W      ;
        movwf  temp_FSR    ;Save FSR
        movf   __FSRImage,W;
        movwf  temp_FSRImage ;Save __FSRImage
     ENDM
#endasm
#else
#asm
     MACRO PUSH
        movf   __WImage,W  ;
        movwf  temp_WImage ;Save __WImage
        movf   0x04,W      ;
        movwf  temp_FSR    ;Save FSR
        movf   __FSRImage,W;
        movwf  temp_FSRImage ;Save __FSRImage
        movf  __longAC_L, W ;
        movwf temp_longAC_L ;
        movf  __longAC_H, W ;
        movwf temp_longAC_H ;
        movf  __longIX_L, W ;
        movwf temp_longIX_L ;
        movf  __longIX_H, W ;
        movwf temp_longIX_H ;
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

#define SaveContext()     #asm " PUSH"
#define RestoreContext()  #asm " POP"

#endif
