/*	HBBS-SBC.C  ---- Program for the HBBS Single Board Computer to be
    used with the HBBS balancer system -- to provide data for angle indication
    for the part being balanced.

    The MCU of this system is normally in an idle state -- waiting for a command
    from the host computer.  When the command is received, it processes the command.

    Normally, the command is to process the signals from the rotary quadrature encoder
    that is coupled to the part being balanced, so that the encoder rotates (more or
    less) in synchronism with the part being balanced.  The encoder is coupled to the
    part using a belt drive and does not usually rotate in a 1:1 ratio with the part.
    There is also some chance of "slippage" between the part and the encoder so some
    precautions must be taken to prevent small amounts of slippage from causing large
    errors.

    The purpose of this unit is to provide the data for an angle indication (the angular
    position of the part being balanced) on the CRT display of the host computer.

    A pulse produced by the "Smart Eye" sensor on the balance system provides a "rotor
    sync" signal which is the basis for the angular position measurements.  This sensor
    is focused on a marking that is on the part being balanced.  When this marking passes
    in front of the sensor, the sync pulse is produced.  The significant feature of this
    sync pulse is either the rising or falling edge of the pulse.  The pulse occurs exactly
    once per rotation of the part being balanced -- the edge of the pulse defining the
    actual "zero degree" position of the part.

    The sync pulse is used to collect the current count in the quadrature encoder counter.
    The value collected corresponds to the encoder count associated with the end of one
    rotation of the part -- which is also the count associated with the beginning of the
    next rotation of the part.  The difference in the counts between two consecutive
    sync pulses is the number of encoder counts per revolution (360 degrees).

    This unit prepares a report and sends it to the host computer.  There are two type of reports
    which may be sent.  These are the "data" report and the "sync" report. Each type of report
    begins with its unique initial ("ID") character and is followed by the rest of the report.

    The "data" report will consist of its initial character, then 8 hex characters which are
    the "encoder count" -- which is the current value contained in the 32 bit quadrature encoder
    counter, then two "end" characters (ASCCR and ASCLF).

    The "sync" report will consist of its initial character, then 8 hex characters which are the
    encoder count associated with the current rotor sync pulse, then the two "end" characters.

    All reports will be transmitted only in response to a "enquiry" command which will be sent by
    the host computer when it is ready to receive a new report.

    When a sync pulse is detected, the unit will read the quadrature encoder count and save it until
    the next "enquiry" command is received from the host computer.  If there is a sync encoder count
    when the enquiry command is received, then the sync report will be sent. If there is no sync
    encoder count when the enquiry command is received, then the "data" report will be sent.

    This program was written by Roger P. Ries ---- February 3, 2009

    Revision History :

    February 9, 2009 --- (no version number change) --- I found that my mechanical test setup (which
    consists of an encoder, pulley, framework, etc. supplied by BalanStar, plus a PITTMAN DC motor
    and its pulley (supplied by Ries Labs, Inc.) came to a stop (when the DC power to the motor was
    turned "off") that there was (very seldom) enough time for the system to obtain two "RSYNC" events
    before the motion stopped. I decided that this might also be true for some of BalanStar's systems,
    and that this would render the angle readout inoperative.  To prevent this, I modified the angle
    readout sensor's firmware so that it would be obtaining and recording the needed RSYNC events
    on a continuous basis during the balance run -- and so that up to two of the most recent RSYNC
    events are stored in the sensor.  When the run ends, and the anglular position sensor is "connected"
    to the HBBS host computer, it will already have the two most recent RSYNC positions available for
    the HBBS host software.  If more RSYNC events occur before the rotation slows to a stop, these will
    be sent to and used by the HBBS host software -- so these changes will not compromise performance
    when a longer "coast down" period is available.

    October 16, 2009 -- Version 1.01 -- Testing at BalanStar discovered a problem using the angle
    sensor above about 4600 RPM.  This version changes the baud rate used by the angle sensor to
    38400 Bits / Second.

    Copyright 2009 --- Ries Labs, Inc. --- All rights reserved.
 */

#pragma option v
#pragma option -l
#define NOLONG /* don't use any of the compiler's built in support for long math */
 // this program is currently designed to work with the PIC16F876 MCU
#pragma option +l



#ifndef __16F876_H
#define __16F876_H
/*
 * MPC Code Development System
 * Header file for Microchip PIC16F876
 *      16F876.H
 * These code may be adapted for any purpose when
 * used with the MPC Code Development system.  No
 * warranty is implied or given as to their usability
 * for any purpose.
 *
 * (c) Copyright 1999 Byte Craft Limited
 * 421 King St.N., Waterloo, ON, Canada, N2J 4E4
 *
 * Nadji Abd-El-Kerim Gali-Ngothe
 *
 * V1.00 NAG 02/99 Initial Version
 * V1.01 AL  10/99 Modified context saving at 0x0004 and POP macros
 *                 now using 'clrf STATUS' instead of bcf STATUS,RPx
 * V1.02 AL  10/99 Fixed ADCON1 bit definitions
 * V1.03 AL  11/99 Modified to support RAM aliasing
 * V1.04 AL  12/99 Modified TXSTA and RCSTA bit field names
 * V1.05 AL  01/00 Added support of ICD (In Circuit Debugger)
 * V1.06 AL  01/00 fixed support for ICD, now reserving 0x70
 * V1.07 AL  01/00 fixed support for ICD, fixed size of NOBANK
 * V1.08 AL  01/00 added bit definitions for EECON1
 * V1.09 AL  03/00 added port definnition for ADRESL
 * V1.10 AL  03/00 Fixed '#pragma has' directive
 */

/* Processor core */
#pragma has PIC14;
#pragma has PIC16F876;

/* Reset and Interrupt vectors */
#ifndef __ICD__
#pragma vector __RESET @ 0x0000;
#else /* __ICD__ */
#pragma vector __RESET @ 0x0001;
#endif /* __ICD__ */

#pragma vector __INT   @ 0x000B;

/*Data Memory*/
#ifdef NOLONG  /* no 16 bit variables used */
/*      bank0 goes from 0x20 to 0x7F
 *      3 bytes of unbanked ram and 5 bytes of banked ram
 *      are reserved for the compiler */
#define B0START (0x20+5)
#define NOBANKSIZE (0x10-3)
#else   /* Normal case */
/*      bank0 goes from 0x20 to 0x7F
 *      all 7 bytes of unbanked ram and 9 bytes of banked ram
 *      are reserved for the compiler */
#define B0START 0x20+9
#define NOBANKSIZE (0x10-7)
#endif /* NOLONG */

#define B1START 0xA0
#define B2START 0x110
#define B3START 0x190
#define B0SIZE 0x70-B0START
#define B1SIZE 0xF0-B1START
#define B2SIZE 0x170-B2START
#define B3SIZE 0x1F0-B3START
#ifdef __ICD__
#define NOBANKSTART 0x71,0xF1,0x171,0x1F1
#pragma memory RAM register [NOBANKSIZE-1] @ NOBANKSTART;
#else /* __ICD__ */
#define NOBANKSTART 0x70,0xF0,0x170,0x1F0
#pragma memory RAM register [NOBANKSIZE] @ NOBANKSTART;
#endif /* __ICD__ */

#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;
#pragma memory RAM bank2 [B2SIZE] @ B2START;
#ifndef __ICD__
#pragma memory RAM bank3 [B3SIZE] @ B3START;
#else /* __ICD__ */
/* reserve 0x1EB,0x1EC,0x1ED,0x1EE,0x1EF for ICD */
#pragma memory RAM bank3 [B3SIZE-5] @ B3START;
#endif /* __ICD__ */

/*
BANK0 U=unbanked B=banked
 0x20                     0x7F
 |                        |
 |                   0x70 |
 |                   |    |
 v                   v    v
|BBBBBBBBBBBBBBBBBBBBUUUUUU|
|<>--------------------<-->|
 ^-- temp_WImage       ^-- temp_WREG
     temp_STATUS           __WImage
     temp_FSRImage         __FSRImage
     temp_FSR              __longIX (2 bytes)
     temp_PCLATH           __longAC (2 bytes)
     temp_longIX (2 bytes)
     temp_longAC (2 bytes)
*/
#ifdef __ICD__
#define ROM_SIZE  0x2000-256 /* Total program memory space ( 8K words - 256 ) */
#define MAXROM    0x2000-256 /* Total program memory space ( 8K words - 256 ) */
#else /* __ICD__ */
#define ROM_SIZE  0x2000     /* Total program memory space ( 8K words) */
#define MAXROM    0x2000     /* Total program memory space ( 8K words) */
#endif /* __ICD__ */

char temp_WREG     @ 0x7F,0xFF,0x17F,0x1FF;
char __WImage      @ 0x7E,0xFE,0x17E,0x1FE;
char __FSRImage    @ 0x7D,0xFD,0x17D,0x1FD;

char temp_WImage   @ 0x20;
char temp_STATUS   @ 0x21;
char temp_PCLATH   @ 0x22;
char temp_FSR      @ 0x23;
char temp_FSRImage @ 0x24;

#ifndef NOLONG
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
#pragma portrw INDF     @ 0x00,0x80,0x100,0x180;
#pragma portrw TMR0     @ 0x01,0x101;
#pragma portrw PCL      @ 0x02,0x82,0x102,0x182;
#pragma portrw STATUS   @ 0x03,0x83,0x103,0x183;
#pragma portrw FSR      @ 0x04,0x84,0x104,0x184;
#pragma portrw PORTA    @ 0x05;
#pragma portrw PORTB    @ 0x06,0x106;
#pragma portrw PORTC    @ 0x07;
#pragma portrw PORTD    @ 0x08;
#pragma portrw PORTE    @ 0x09;
#pragma portrw PCLATH   @ 0x0A,0x8A,0x10A,0x18A;
#pragma portrw INTCON   @ 0x0B,0x8B,0x10B,0x18B;
#pragma portrw PIR1     @ 0x0C;
#pragma portrw PIR2     @ 0x0D;
#pragma portrw TMR1L    @ 0x0E;
#pragma portrw TMR1H    @ 0x0F;
#pragma portrw T1CON    @ 0x10;
#pragma portrw TMR2     @ 0x11;
#pragma portrw T2CON    @ 0x12;
#pragma portrw SSPBUF   @ 0x13;
#pragma portrw SSPCON   @ 0x14;
#pragma portrw CCPR1L   @ 0x15;
#pragma portrw CCPR1H   @ 0x16;
#pragma portrw CCP1CON  @ 0x17;
#pragma portrw RCSTA @ 0x18; /* receive status and control register */
#define RX9D 0 /* 9th bit of received data (can be parity bit) */
#define OERR 1 /* overrun error bit */
#define FERR 2 /* framing error bit */
#define CREN 4 /* continuous receive enable bit */
#define SREN 5 /* single receive enable bit */
#define RX9  6 /* 9-bit receive enable bit */
#define SPEN 7 /* serial port enable bit */
#pragma portrw TXREG    @ 0x19;
#pragma portrw RCREG    @ 0x1A;
#pragma portrw CCPR2L   @ 0x1B;
#pragma portrw CCPR2H   @ 0x1C;
#pragma portrw CCP2CON  @ 0x1D;
#pragma portrw ADRESH   @ 0x1E;
#pragma portrw ADCON0   @ 0x1F;

#pragma portrw OPTION   @ 0x81,0x181;
#pragma portrw TRISA    @ 0x85;
#pragma portrw TRISB    @ 0x86,0x186;
#pragma portrw TRISC    @ 0x87;
#pragma portrw PIE1     @ 0x8C;
#pragma portrw PIE2     @ 0x8D;
#pragma portrw PCON     @ 0x8E;
#pragma portrw SSPCON2  @ 0x91;
#pragma portrw PR2      @ 0x92;
#pragma portrw SSPADD   @ 0x93;
#pragma portrw SSPSTAT  @ 0x94;
#pragma portrw TXSTA @ 0x98; /* transmit status and control register */
#define TX9D 0 /* 9th bit of transmit data (can be parity) */
#define TRMT 1 /* transmit shift register status bit */
#define BRGH 2 /* high baud rate select bit */
#define SYNC 4 /* USART mode select bit */
#define TXEN 5 /* transmit enable bit */
#define TX9  6 /* 9-bit transmit enable */
#define CSRC 7 /* clock source select bit */
#pragma portrw SPBRG    @ 0x99;
#pragma portrw ADRESL   @ 0x9E;
#pragma portrw ADCON1   @ 0x9F;

/* STATUS register bits */
#define C       0
#define DC      1
#define Z       2
#define NOT_PD  3
#define PD_     3
#define NOT_TO  4
#define TO_     4
#define RP0     5
#define RP1     6
#define IRP     7

/* Special-purpose registers, Bank2 */
#pragma portrw EEDATA   @ 0x10C;
#pragma portrw EEADR    @ 0x10D;
#pragma portrw EEDATH   @ 0x10E;
#pragma portrw EEADRH   @ 0x10F;

/* Special-purpose registers, Bank3 */
#pragma portrw EECON1   @ 0x18C;
#define EERD    0
#define EEWR    1
#define EEWREN  2
#define EEWRERR 3
#define EEPGD   7
#pragma portrw EECON2   @ 0x18D;

/* PORTA register bits (only special pins) */
#define AN0     0
#define AN1     1
#define AN2     2
#define AN3     3
#define T0CKI   4
#define AN4     5
#define SS_     5

/* PORTB register bits (only special pins) */
#define INT     0

/* PORTC register bits (only special pins) */
#define T1CKI   0
#define T1OSI   0
#define T1OSO   1
#define CCP2    1
#define CCP1    2
#define SCK     3
#define SCL     3
#define SDI     4
#define SDA     4
#define SDO     5
#define TX      6
#define CK      6
#define RX      7
#define DT      7

/* INTCON register bits */
#define RBIF    0
#define INTF    1
#define T0IF    2
#define RBIE    3
#define INTE    4
#define T0IE    5
#define PEIE    6
#define GIE     7

/* PIR1 register bits */
#define TMR1IF  0
#define TMR2IF  1
#define CCP1IF  2
#define SSPIF   3
#define TXIF    4
#define RCIF    5
#define ADIF    6
#define PSPIF   7

/* PIR2 register bits */
#define CCP2IF  0
#define BCLIF   3
#define EEIF    4

/* T1CON register bits */
#define TMR1ON  0
#define TMR1CS  1
#define T1SYNC_ 2
#define T1OSCEN 3
#define T1CKPS0 4
#define T1CKPS1 5

/* T2CON register bits */
#define T2CKPS0 0
#define T2CKPS1 1
#define TMR2ON  2
#define TOUTPS0 3
#define TOUTPS1 4
#define TOUTPS2 5
#define TOUTPS3 6

/* SSPCON register bits */
#define SSPM0   0
#define SSPM1   1
#define SSPM2   2
#define SSPM3   3
#define CKP     4
#define SSPEN   5
#define SSPOV   6
#define WCOL    7

/* CCP1CON Bits */
#define CCP1M0  0
#define CCP1M1  1
#define CCP1M   2
#define CCP1M3  3
#define CCP1Y   4
#define CCP1X   5

/* CCP2CON register bits */
#define CCP2M0  0
#define CCP2M1  1
#define CCP2M2  2
#define CCP2M3  3
#define CCP2Y   4
#define CCP2X   5

/* ADCON0 register bits */
#define ADON    0
#define GO      2
#define DONE_   2
#define CHS0    3
#define CHS1    4
#define CHS2    5
#define ADCS0   6
#define ADCS1   7

/* OPTION register bits */
#define PS0     0
#define PS1     1
#define PS2     2
#define PSA     3
#define T0SE    4
#define RTE     4
#define T0CS    5
#define RTS     5
#define INTEDG  6
#define RBPU_   7

/* PIE1 register bits */
#define TMR1IE  0
#define TMR2IE  1
#define CCP1IE  2
#define SSPIE   3
#define TXIE    4
#define RCIE    5
#define ADIE    6
#define PSPIE   7

/* PIE2 Bits */
#define CCP2IE  0
#define BCLIE   3
#define EEIE    4

/* PCON register bits */
#define BOR_    0
#define POR_    1

/* SSPSTAT register bits */
#define BF      0
#define UA      1
#define RW_     2
#define R       2
#define W_      2
#define S       3
#define P       4
#define DA_     5
#define D       5
#define A_      5
#define CKE     6
#define SMP     7

/* ADCON1 Bits */
#define PCFG0   0
#define PCFG1   1
#define PCFG2   2
#define PCFG3   3
#define ADFM    7

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

/* Save context when handling interrupts */
#asm
     org  4
     movwf  temp_WREG     ;goes to 0x7F             0004h
     swapf  STATUS,W      ;                         0005h
     clrf   STATUS        ;                         0006h
     movwf  temp_STATUS   ;Save STATUS              0007h
     movf   PCLATH, W     ;                         0008h
     movwf  temp_PCLATH   ;Save PCLATH              0009h
     clrf   PCLATH        ;Clear PCLATH             000Ah
#endasm

#pragma memory ROM [MAXROM - 0x000E]  @ 0x000E;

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
        CLRF  STATUS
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
        CLRF  STATUS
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

#ifdef __ICD__
#pragma __CONFIG @ 0x0000 = 0; /* put a NOP at 0x0000 */
#endif /* __ICD__ */

#endif


enum BOOL
{
	FALSE,
	TRUE
};

/* commands which can be received from the HBBS host computer */
#define ENQUIRY       '1'  /* HBBS host command -- request for a rotor position report */
#define SEND_SIGNON   '2'  /* send the signon message */
/* note that neither of the re-start commands will reset the quadrature counter */
#define COLD_START    '0'  /* HBBS host command -- perform a cold re-start using the COPS system */
#define WARM_START    '3'  /* HBBS host command -- perform a warm re-start */
#define REPORT_RESET  '4'  /* HBBS host command -- report if a reset has occurred */
#define IDENTIFY_VER  '8'  /* HBBS host command -- identify the firmware version */
#define IDENTIFY_DEV  '9'  /* HBBS host command -- identify device command - respond with "my identity" */
#define MY_IDENTITY   '1'  /* identity character for the HBBS angle sensor */
#define MY_VERSION    '1'  /* short indentification for the firmware version */

/* CONFIGURATION SETTINGS */
/* define which controls whether the HIGH or LOW range of baud rates is used */
#define BR_HIGH        0  /* set to 1 for "high" baud async baud rates, 0 for "low" baud rates */
/* define which controls whether or not the watchdog timer hardware will be used */
#define USE_WDT     TRUE  /* set to TRUE to used the hardware watchdog timer circuit, FALSE to not use it */
/* defines for the MCU configuration */
/* set the configuration bits (are in EPROM, above the normal 8K words) at 0x2007 */
/* defines that are not in the ByteCraft header file */
/* FOSC1   FOSC0
]  1       1       RC Oscillator
   1       0       HS (high speed) crystal oscillator (also compatible with external osc)
   0       1       XT crystal or ceramic resonator (lower speed - up to ~ 4 MHz)
   0       0       LP low power (up to ~ 200 KHz ) crystal or ceramic resonator */
#define FOSC0            1  /* oscillator type config bits */
#define FOSC1            2
#define WDTE             4  /* watchdog timer enable bit */
#define PWRTEL           8  /* power up timer enable bit (active low) */
/* both sets of code protection bits must be set to the same
   values before the code protection scheme is enabled.
   CP1  CP0
   1    1    program memory code protection is turned "off"
   1    0    0x800 to 0xFFF is code protected
   0    1    0x400 to 0xFFF is code protected
   0    0    0x000 to 0xFFF (entire code memory) is code protected  */
#define CP00            16  /* code protection bits (1st copy) */
#define CP01            32
#define BODEN           64  /* brown out reset enable */
#define LVP            128  /* Low Voltage In Circuit Programming Enable Bit */
#define CPD            256  /* Data EE Memory Code Protection Disable bit (1 disables EEPROM code protection) */
#define WRT0           512  /* un-protected program (Flash) memory write enable (flash writable under EECON control) */
#define UNIMP         1024  /* not implemented (reads 1) in PIC16F87X devices (the X means 3, 4, 6, or 7) */
#define WRT1          1024  /* implemented in PIC16F87XA devices (the X means 3, 4, 6, or 7) -- i.e. "A" devices */
#define DEBUG         2048  /* Debug feature disable (1 disables In circuit debugger) and allows RB6 and RB7 to be I/O */
#define CP10          4096  /* code protection bits (must be set or reset same as CP00) */
#define CP11          8192  /* code protection bits (must be set or reset same as CP01) */
#define CP_OFF      0x3030  /* all code protection is disabled */
#define CP_ON       0x0000  /* code protection is enabled for entire FLASH EPROM */
#define DP_OFF         CPD  /* data memory protection is turned OFF */
#define DP_ON            0  /* data memory protection is turned ON */
/* CP_OFF ===> code protection bits OFF (ones) (code protection disabled) */
/* watchdog timer is enabled or disabled as set above */
/* FOSC1,FOSC0 = 10 to select the high speed crystal oscillator option */
/* PWRTEL = 0 to enable the power up reset timer */
/* BODEN = 1 --- enable brown out detection reset */
/* LVP = 0 --- disables low voltage in-circuit serial programming */
/* WRT = 0 --- disables writing to the FLASH memory under EECON control */
/* CPD = 1 --- data EEPROM is protection is turned OFF */
/* DEBUG = 1 --- disables in circuit debugger and allows RB6 and RB7 to be used for I/O */
#if ( USE_WDT == TRUE )
#pragma __CONFIG @ 0x2007 = CP_ON | DP_ON | BODEN | DEBUG | WDTE | FOSC1;
#else
#pragma __CONFIG @ 0x2007 = CP_ON | DP_ON | BODEN | DEBUG | FOSC1;
#endif

struct b2    /* definition of two byte stucture variable */
{
    int lo;
    int hi;
};

union ul2b  /* definition of variable - both unsigned long and two bytes */
{
    unsigned long ul; /* 16 bit unsigned long (word) accessibility */
    struct b2 b;      /* two bytes accessibility  */
};

/* note: it is a good idea to define this structure in the order
   llb, lmb, hmb since this is the storage order used by the
   PIC MCUs -- so values stored using this structure will be in the
   same order as long values stored by the MCU. This mainly avoids
   confusion.  There is no 24 bit variable which could be combined
   with this structure in a union that would mandate the given order. */
struct b3
{
	unsigned int llb;
	unsigned int lmb;
	unsigned int hmb;
};

/* note: it is a good idea to define this structure in the order
   llb, lmb, hmb, hhb since this is the storage order used by the
   PIC MCUs -- so values stored using this structure will be in the
   same order as long values stored by the MCU. This mainly avoids
   confusion.  There is no 32 bit variable which could be combined
   with this structure in a union that would mandate the given order. */
struct b4
{
	unsigned int llb;
	unsigned int lmb;
	unsigned int hmb;
	unsigned int hhb;
};

/* Some Common ASCII characters */
#define ASCCR            13  /* ASCII carraige return */
#define ASCLF            10  /* ASCII line feed */
#define ASCBL            32  /* ASCII blank (space) character */

/* #define the baud rate & timing constants according to the crystal frequency */
#define XOSCFREQ    3  /* set this define to match the oscillator crystal frequency (3 for 19.6608 MHz) */
/* note: bit #2 of TXSTA must be set if BR_HIGH is defined as 1 (true) and this is currently not done in this
   firmware.  bit #2 must be cleared if BR_HIGH is defined as 0 (false) -- this is how the firmware
   currently sets TXSTA -- but currently is not dependent on the define BR_HIGH.  This means that currently
   all the baud rate values used must be "low" speed ones. */
/* defines for SPBRG if the crystal frequency is 9.8304 MHz:
X	HIGH	LOW
0	614400	153600
1	307200	76800
2	204800	51200
3	153600	38400
4	122880	30720
5	102400	25600
6	87771	21943
7	76800	19200
15	38400	9600
31	19200	4800
63	9600	2400
127	4800	1200
255	2400	600
*/
#if XOSCFREQ == 0
#if BR_HIGH == 1
#define BR614400        0
#define BR307200        1
#define BR204800        2
#define BR153600        3
#define BR122880        4
#define BR102400        5
#else
/* note: the following defines require the LOW speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is LOW */
#define BR153600        0    /* 153600 bps */
#define BR76800         1    /* 76800 bps */
#define BR51200         2    /* 51200 bps */
#define BR38400         3    /* 38400 bps */
#define BR19200         7    /* 19200 bps */
#define  BR9600        15    /* 9600 bps  */
#define  BR4800        31    /* 4800 bps  */
#define T2SECS         75    /* timer #1 overflow every 26.66667 milliseconds, so 75 overflows = 2.000 seconds */
#endif
#endif

#if XOSCFREQ == 1
/* defines for SPBRG if the crystal frequency is 12.288 MHz */
/* note: the following defines require the HIGH speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is HIGH */
#if BR_HIGH == 1
#define BR768000        0    /* 768000 bps */
#define BR384000        1    /* 384000 bps */
#define BR256000        2
#define BR192000        3
#define BR153600        4
#define BR128000        5
#define BR109714        6
/* note: the following defines require the LOW speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is LOW */
#define BR192000        0    /* 192000 bps */
#define BR96000         1    /* 96000 bps */
#define BR64000         2    /* 64000 bps */
#define BR48000         3    /* 48000 bps */
#define BR38400         4    /* 38400 bps */
#define BR19200         9    /* 19200 bps */
#define  BR9600        19    /* 9600 bps  */
#define  BR4800        39    /* 4800 bps  */
#endif
#endif

#if XOSCFREQ == 2
/* defines for SPBRG if the crystal frequency is 14.7456 MHz
X	HIGH	LOW
0	921600	230400
1	460800	115200
2	307200	76800
3	230400	57600
4	184320	46080
5	153600	38400
6	131657	32914
7	115200	28800
8	102400	25600
9	92160	23040
10	83782	20945
11	76800	19200
23	38400	9600
47	19200	4800
95	9600	2400
191	4800	1200
*/
/* note: these following defines require the HIGH speed option settting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is HIGH */
#if BR_HIGH == 1
#define  BR921600        0    /* 921600 bps */
#define  BR460800        1    /* 460800 bps */
#else
/* note: the following defines require the LOW speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is LOW */
#define  BR230400        0    /* 230400 bps */
#define  BR115200        1    /* 115200 bps */
#define  BR76800         2    /* 76800 bps */
#define  BR57600         3    /* 57600 bps */
#define  BR38400         5    /* 38400 bps */
#define  BR19200        11    /* 19200 bps */
#define  BR9600         23    /* 9600 bps  */
#define  BR4800         47    /* 4800 bps  */
#endif
#endif

#if XOSCFREQ == 3
/* defines for SPBRG if the crystal frequency is 19.6608 MHz:
X	HIGH	LOW
0	1228800	307200
1	614400	153600
2	409600	102400
3	307200	76800
4	245760	61440
5	204800	51200
6	175543	43886
7	153600	38400
8	136533	34133
9	122880	30720
10	111709	27927
11	102400	25600
12	94523	23631
13	87771	21943
14	81920	20480
15	76800	19200

31	38400	9600
63	19200	4800
127	9600	2400
255	4800	1200
*/
/* note: the following defines require the HIGH speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is HIGH */
#if BR_HIGH == 1
#define  BR1228800       0    /* 1,228,800 bps */
#define  BR614400        1    /* 614400 bps */
#define  BR409600        2    /* 409600 bps */
#define  BR307200        3    /* 307200 bps */
#define  BR245760        4    /* 245760 bps */
#define  BR204800        5    /* 204800 bps */
#define  BR175543        6    /* 175543 bps */
#define  BR153600        7    /* 153600 bps */
#define  BR122880        9    /* 122880 bps */
#define  BR76800        15    /*  76800 bps */
#define  BR38400        31    /*  38400 bps */
#else
/* note: the following defines require the LOW speed option setting
   i.e. BRGH bit (bit #2, value = 4) in TXSTA is LOW */
#define  BR307200        0    /* 307200 bps */
#define  BR153600        1    /* 153600 bps */
#define  BR76800         3    /* 76800 bps */
#define  BR38400         7    /* 38400 bps */
#define  BR19200        15    /* 19200 bps */
#define  BR9600         31    /* 9600 bps  */
#define  BR4800         63    /* 4800 bps  */
#endif
#define T1SEC          75    /* timer #1 overflows every 13.3333333 milliseconds, so 75 overflows = 1.000 seconds */
#define T2SECS        150    /* timer #1 overflows every 13.3333333 milliseconds, so 150 overflows = 2.000 seconds */
#endif

/* the PIC16F876 PORT A has 6 bits */
#define SPRA0           0  /* spare bit (output) */
#define SPRA1           1  /* spare bit (output) */
#define SPRA2           2  /* spare bit (output) */
#define SPRA3           3  /* spare bit (output) */
#define SPRA4           4  /* spare bit (output) */
#define SPRA5           5  /* spare bit (output) */
#define TRISA_VAL    0x00  /* all bits outputs */
#define PORTA_IV     0x00  /* initial value is all outputs low */

/* defines for PORTB */
#define RB0             0
#define RB1             1
#define RB2             2
#define RB3             3
#define RB4             4
#define RB5             5
#define RB6             6
#define RB7             7
#define TRISB_IV     0x00  /* all PORTB bit are (initially) outputs */
#define PORTB_IV     0x00  /* all bits are set for low output */
#define ALL_OUTPUT   0x00  /* all bits are outputs */
#define ALL_INPUT    0xFF  /* all bits are inputs */

/* defines for PORTC */
/* bits 4 and 5 are currently spares and programmed as outputs set to zero */

#define WR            0  /* quadrature counter SEL1 address selector (output) */
#define RD            1  /* quadrature counter SEL2 address selector (output) */
                           /* CCP1 (smart eye sync pulse causes CCP1 interrupt) (input) */
#define ND           3  /* quadrature counter output enable (active low) (output) */
#define CS           4  /* spare bit (output) */
#define CD           5  /* spare bit (output) */
#define TXD             6  /* ASYNC TRANSMIT DATA output -- set as an output */
#define RXD             7  /* ASYNC RECEIVE DATA input -- set as an input */

#define TRISC_VAL    0x84  /* bits 0, 1, 3, 4, 5, 6 are outputs, 2 and 7 are inputs */
#define PORTC_IV     0x48  /* bits 0, 1, 2, 4, 5, 7 are zero, 3 and 6 are 1 */

/* watchdog timer information:

   WDT time-out times:

   PS2 PS1 PS0   time out interval
     0   0   0   18 to 33 milliseconds
     0   0   1   36 to 66 milliseconds
     0   1   0   72 to 132 milliseconds
     0   1   1   144 to 264 milliseconds
     1   0   0   288 to 528 milliseconds
     1   0   1   576 to 1056 milliseconds
     1   1   0   1.152 to 2.112 seconds
     1   1   1   2.304 to 4.224 seconds
*/

#define ASCNUL 0x00  /* ASCII Null Character */
#define ASCSOH 0x01  /* ASCII Start of Header */
#define ASCSTX 0x02  /* ASCII Start of Text */
#define ASCETX 0x03  /* ASCII End of Text */
#define ASCEOT 0x04  /* ASCII End of Transmission */
#define ASCENQ 0x05  /* ASCII Enquiry */
#define ASCACK 0x06  /* ASCII Acknowledge */
#define ASCBEL 0x07  /* ASCII Bell */
#define ASCBS  0x08  /* ASCII Back space */
#define ASCHT  0x09  /* ASCII Horizontal tab */
#define ASCLF  0x0a  /* ASCII Line Feed */
#define ASCVT  0x0b  /* ASCII Vertical Tab */
#define ASCFF  0x0c  /* ASCII Form Feed */
#define ASCCR  0x0d  /* ASCII Carraige Return */
#define ASCSO  0x0e  /* ASCII Shift Out */
#define ASCSI  0x0f  /* ASCII Shift In */
#define ASCDLE 0x10  /* ASCII Data Link Escape */
#define ASCXON 0x11  /* ASCII X-ON  */
#define ASCDC1 0x11  /* ASCII Device Control 1 */
#define ASCDC2 0x12  /* ASCII Defice Control 2 */
#define ASCXOF 0x13  /* ASCII X-Off */
#define ASCDC3 0x13  /* ASCII Device Control 3 */
#define ASCDC4 0x14  /* ASCII Device Control 4 */
#define ASCNAK 0x15  /* ASCII Negative Acknowledge */
#define ASCSYN 0x16  /* ASCII Synchronous Idle */
#define ASCETB 0x17  /* ASCII End of Transmission Block */
#define ASCCAN 0x18  /* ASCII Cancel */
#define ASCEM  0x19  /* ASCII End Of Medium */
#define ASCSUB 0x1a  /* ASCII Substitute */
#define ASCESC 0x1b  /* ASCII Escape charater */
#define ASCFS  0x1c  /* ASCII File Seperator */
#define ASCGS  0x1d  /* ASCII Group Seperator */
#define ASCRS  0x1e  /* ASCII Record Seperator */
#define ASCSP  0x20  /* ASCII Space */
#define ASCBLK 0x20  /* ASCII Blank Character */
#define ASCDEL 0x7f  /* ASCII Delete Character */

#define ASCROT 0xff  /* the ASCII character that is sent once every rotation during a run to indicate
                        that the rotor is rotating, and to prevent communications time-out during the
                        run. (this was an ASCII Null character in earlier versions of the firmware and
                        software. */

union ul2b CapCnt;         // timer #1 count for the most recent input capture event
struct b4 EncCnt;          // the most recent value read from the quadrature encoder
struct b4 NewSyncCount;    // the most recent "sync" quadrature encoder count
struct b4 SavedSyncCount1; // the most recent saved "sync" quadrature encoder count
struct b4 SavedSyncCount2; // the next most recent saved "sync" quadrature encoder count
int CmdChar;               // Command Character -- received from the host computer

/* declare boolean variables */
bits flags;                    /* flag (bits) register */
#define REPORT_SVC        0   // becomes TRUE when the report is being transmitted
#define HAS_SYNC_CNT      1   // becomes TRUE when a sync encoder count has been obtained, and
                              // becomes FALSE when it has been saved to SyncCount1;
#define HAS_SYNC_CNT1     2   // becomes TRUE when a sync encoder count #1 has been recorded and
                              // becomes FALSE when the sync encoder count #1 has been transmitted.
#define HAS_SYNC_CNT2     3   // becomes TRUE when a sync encoder count #2 has been recorded and
                              // becomes FALSE when the sync encoder count #2 has been transmitted.
#define TIMER1_OVERFLOW   4   // becomes TRUE when a timer1 overflow has occurred
#define RESET_OCCURRED    5   // becomes TRUE when a reset has occurred, FALSE when reported

char ReportBufr[ 12 ];        // an initial character, 8 hex data characters, 2 end characters, and a null char */
int ReportBufrIndex;          // index into the report -- used when creating the report and also when sending it */


const char Signon0[] = "HBBS Angular Position Sensor ----- Version 1.02 ------- LRD = 22 OCT 2009\r\n";
const char Signon1[] = "Copyright 2009 ------------ Ries Labs, Inc. -------- All Rights Reserved.\r\n";
const char HexTbl[] = "0123456789ABCDEF";

/*  This interrupt is caused by input capture #1 -- which operates from Timer #1
    The input capture value is read, but ignored (i.e. not used by the program).

    This interrupt can also be caused by Timer #1 overflow.  Timer #1 overflow
    should occur at a 75 Hz rate. This part of the interrupt is used as part of
    a COPS (computer operating properly system -- or "watchdog timer") and also
    provides an external indication that the microcontroller is operating, as
    a square wave output signal (MCU activity signal) at pin #15 of the micro-
    controller.

    Input capture occurs when the Rotor Sync Pulse derived from the Smart Eye
    optical sensor is received.  The input capture register value is not used
    for anything by the current firmware.  The input capture interrupt is just
    a convenient way to trigger on the sync pulse and have the ability to trigger
    on a choice of positive or negative edge sensitive triggering (although it is
    expected that only "rising" edge triggering will be used because the rising
    edge of the rotor sync pulse is what is effective in the context of the HBBS
    "main" circuit board.

    During the phase where the operator is manually positioning the rotor to the
    desired angular position, the "active" edge of the rotor sync pulse will be
    positive going for one direction of rotation and negative going for the other
    direction of rotation -- so it might become necessary (or at least desirable)
    to be able to sense either edge polarity.  It is expected that the rotor sync
    pulses can be safely ignored during this phase of operation (i.e. during the
    manual positioning phase), so this capability is present in the design on a
    "just in case it is needed" basis.  */



void MCR() {
// Performs Master RESET
PORTC.CS  = 0;
PORTC.RD  = 1;
PORTC.CD  = 1;


PORTB.RB7 = 0;
PORTB.RB6 = 0;
PORTB.RB5 = 1;
PORTB.RB4 = 0;
PORTB.RB3 = 0;
PORTB.RB2 = 0;
PORTB.RB1 = 0;
PORTB.RB0 = 0;


PORTC.CS  = 1;

//Performs SUB-RESET
PORTC.CS  = 0;
PORTC.RD  = 1;
PORTC.CD  = 1;


PORTB.RB7 = 0;
PORTB.RB6 = 0;
PORTB.RB5 = 0;
PORTB.RB4 = 0;
PORTB.RB3 = 0;
PORTB.RB2 = 1;
PORTB.RB1 = 0;
PORTB.RB0 = 0;


PORTC.CS  =1;

}

void ICR ()
{
//Enables A/B, Sets up pin 3-4

PORTC.CS  = 0;
PORTC.RD  = 1;
PORTC.CD  = 1;


PORTB.RB7 = 0;
PORTB.RB6 = 1;
PORTB.RB5 = 0;
PORTB.RB4 = 1;
PORTB.RB3 = 1;
PORTB.RB2 = 0;
PORTB.RB1 = 0;
PORTB.RB0 = 0;


PORTC.CS  = 1;


}

void OCCR ()

{

PORTC.CS  = 0;
PORTC.RD  = 1;
PORTC.CD  = 1;


PORTB.RB7 = 1;
PORTB.RB6 = 0;
PORTB.RB5 = 0;
PORTB.RB4 = 1;
PORTB.RB3 = 1;
PORTB.RB2 = 1;
PORTB.RB1 = 0;
PORTB.RB0 = 0;


PORTC.CS  = 1;

}

void QR()

{

PORTC.CS  = 0;
PORTC.RD  = 1;
PORTC.CD  = 1;


PORTB.RB7 = 1;
PORTB.RB6 = 1;
PORTB.RB5 = 0;
PORTB.RB4 = 0;
PORTB.RB3 = 0;
PORTB.RB2 = 0;
PORTB.RB1 = 1;
PORTB.RB0 = 1;


PORTC.CS  = 1;

}



void INT7166()
{

TRISB = ALL_OUTPUT;
INTCON.GIE = TRUE ;

MCR ();
ICR ();
OCCR();
QR();

}



void __INT()
{
	bits t;

	SaveContext();
	t = PIR1;  // read and save the contents of the PIR1 register
	if ( t.CCP1IF ) // input capture event occurred (possible "sync" pulse received)
	{
	PORTC.CS  = 0;
PORTC.RD  = 1;
PORTC.CD  = 1;


PORTB.RB7 = 0;
PORTB.RB6 = 0;
PORTB.RB5 = 0;
PORTB.RB4 = 0;
PORTB.RB3 = 0;
PORTB.RB2 = 0;
PORTB.RB1 = 0;
PORTB.RB0 = 1;

		TRISB = ALL_INPUT; /* change the port B bits to be all input bits */
		PORTC.CS = 0;
		PORTC.ND = 0;/* enable the output of the encoder -- this also "latches" the encoder count */

		NewSyncCount.hhb = PORTB.RB0;/* read MSB of the counter */
	
		NewSyncCount.hmb = PORTB.RB1;/* read high middle byte of the counter */

		NewSyncCount.lmb = PORTB.RB2; /* read low middle byte of the counter */
		NewSyncCount.llb = PORTB.RB3; /* read LSB of the counter */
		PORTC.CS = 1;





 /* disable the output of the encoder -- and "un-latch" the encoder count */
		TRISB = ALL_OUTPUT;

	PORTC.CS  = 0;
PORTC.RD  = 1;
PORTC.CD  = 1;


PORTB.RB7 = 0;
PORTB.RB6 = 0;
PORTB.RB5 = 0;
PORTB.RB4 = 0;
PORTB.RB3 = 1;
PORTB.RB2 = 0;
PORTB.RB1 = 0;
PORTB.RB0 = 0;

	PORTC.CS  = 1;

 /* change the port B bits to be all output bits again */
		PORTB = 0;          /* and all of the output bits are programmed low */
		flags.HAS_SYNC_CNT = TRUE;
		/* read and discard the current capture count -- and clear the interrupt flag */
        CapCnt.lo = CCPR1L;
        CapCnt.hi = CCPR1H;
		PIR1.CCP1IF = FALSE;

	}
	if ( t.TMR1IF ) /* timer #1 overflow occurred */
	{
		PIR1.TMR1IF = FALSE; /* clear the timer #1 overflow interrupt flag */
		 /* toggle this pin (MCU pin 15) to show MCU timer overlow interrupt activity */
		/* this pin will show a 37.5 Hz square wave during normal operation of the MCU */
		flags.TIMER1_OVERFLOW = TRUE;
	}
	RestoreContext();
}

/*  Serial Interface Routines */

/*  return TRUE if TXREG is empty (TXSTA.TRMT = TRUE) */
int TransmitStatusSci( void )
{
	return( TXSTA.TRMT );
}

void TransmitCharSci( char c )
{
    TXREG = c;  /* just send the character */
}

void TransmitCharWaitSci( char c )
{
    while( !TransmitStatusSci() );  /* wait (if necessary) till TXREG is empty (TRMT = 1) */
    TXREG = c;  /* then send the character */
}

int ReceiveStatusSci( void ) /* report the status of the serial input port */
{
	if ( RCSTA.OERR == TRUE )   /* serial receiver overrun error detected */
	{
		/* ignore the overrun error -- but clear the overrun error -- because an overrun
		   error will cause the receiver to be inhibited from further reception */
		RCSTA.CREN = 0;         /* turn the receive enable bit "off" */
		RCSTA.CREN = 1;         /* turn the receive enable bit back "on" */
		return FALSE;
	}
	return PIR1.RCIF;  /* return the value of the receive interrupt flag (receive ready status bit) */
}

int ReceiveCharSci( void )   /* get a character from the serial input port */
{
    /* read the received character (will clear the RXRDY status bit if RCREG becomes empty) */
    return RCREG;                /* return the received character */
}

#if 0  /* not used by this version of the firmware */
int ReceiveCharWaitSci( void )   /* get a character from the serial input port */
{
    while( ReceiveStatusSci() == FALSE ); /* wait until a character has been received */
    /* read the received character (will clear the RXRDY status bit if RCREG becomes empty) */
    return RCREG;                /* return the received character */
}
#endif

/*  routines to send the signon message */
void SendMsgSci( char far * ptr )      /* Print a (null terminated string) message from ROM */
{
	char pmc;
	
    while( 1 )
    {
    	pmc = *ptr++;
    	if ( pmc == 0 ) return;
		TransmitCharWaitSci( pmc );
	}
}

/*  send the signon message to the host computer system. */
void SendSignonMsgSci( void )
{
    SendMsgSci( Signon0 );
    SendMsgSci( Signon1 );
}

/*  VarsInit() --- initialize the system variables */
/*  note: it currently looks to me like the startup code does not
    initialize the variables to zero.  Be sure that all important
    variables are initialized before using them -- do not assume
    that they are initialized to zero on startup */
void VarsInit( void )
{
    flags = 0; /* set all flags to FALSE */
    flags.RESET_OCCURRED = TRUE; /* except the "reset occurred" flag */


}

/*  System Initialization Routine.  This routine is called FIRST at power up and/or
    whenever a reset of any kind occurs (including 	WARM_START and COLD_START commands, etc.)
    This routine is also called if the Watchdog Timer times out or if a "brown
    out" occurs.  */
void SysInit( void )
{
	// first be sure everything is set to the RESET condition
	OPTION = 0xff; // this is "OPTION_REG" in the Microchip data sheets
	// portb pullups are disabled, interrupt on rising edge of RB0/INT pin, timer 0 clock
	// source is RA4/T0CKI pin, timer 0 triggers on falling edge of RA4/T0CKI, prescaler
	// is assigned to the watchdog timer, prescaler divides by 128 (2.304 to 4.224 second
	// watchdog time out time)
	INTCON = 0x00;
	PIE1 = 0x00; // disable many periperal interrupts
	PIR1 = 0x00; // clear pending peripheral interrupts
	PIE2 = 0x00; // disable other peripheral interrupts
	PIR2 = 0x00; // clear pending peripheral interrupts
	PCON = 0x00; // clear Power On Reset and Brown Out Reset bits
	PORTA = 0x00;
	TRISA = 0xff;
	PORTB = 0x00;
	TRISB = 0xff;
	PORTC = 0x00;
	TRISC = 0xff;
	EECON1 = 0x00;
	T1CON = 0x00;
	T2CON = 0x00;
	CCP1CON = 0x00;
	CCP2CON = 0x00;
	SSPSTAT = 0x00;
	SSPCON = 0x00;
	SSPCON2 = 0x00;
	ADCON0 = 0x00;   // we are not using the ADC -- it is turned "OFF"
	ADCON1 = 0x00;
// set up the peripherals and ports according to this unit
#if ( BR_HIGH == TRUE )
	TXSTA = 0x26; // transmit enabled, 8 bit mode, asynchronous mode, high speed setup
#else
	TXSTA = 0x22; // transmit enabled, 8 bit mode, asynchronous mode, low speed setup
#endif
	RCSTA = 0x90; // receiver is enabled, 8 bit mode, continuous receive enabled, address detection disabled, errors cleared
	TRISA = TRISA_VAL;
	PORTA = PORTA_IV;
	TRISB = TRISB_IV;
	PORTB = PORTB_IV;
	TRISC = TRISC_VAL;
	PORTC = PORTC_IV;
//	SPBRG = BR9600;      // set the serial port baud rate
	SPBRG = BR38400;     // set the serial port baud rate
	RCSTA.SPEN = TRUE;   // enable async serial port operation
	TXSTA.TXEN = TRUE;   // set transmit enable
	RCSTA.CREN = TRUE;   // set receive enable
	T1CON.TMR1ON = TRUE; // enable timer #1 (with above, timer runs at Fosc / 4)
	// set up timer #1 with capture/compare unit #1 for an input capture function on every rising edge
	CCP1CON = 0x05;      // CCP1 used in input capture mode, every rising edge
	VarsInit();          /* initialize the system variables */
#if 1  /* set to 0 when testing using MPC Simulator --- set to 1 for normal operation */
	INTCON.PEIE = TRUE; // peripheral interrupt enable
	PIE1.CCP1IE = TRUE; // CCP1 interrupt enable
	PIE1.TMR1IE = TRUE; // Timer #1 overflow interrupt enable
	INTCON.GIE = TRUE;  // global interrupt enable
#endif
}

/* routines used to generate and transmit the reports that are sent from
   this system to the HBBS host PC */

/* convert a numeric nybble value to the corresponding HEX character.
   convert 0 to '0', 1 to '1', ... 10 to 'A', 11 to 'B', 12 to 'C', 13 to 'D', 14 to 'E', 15 to 'F' */
char HexToAscii( unsigned int v )
{
	return( HexTbl[ v ] );
}

/* convert a byte of data into the corresponding two HEX characters and put them into the report buffer */
void BufrHexByte( unsigned int b )
{
    unsigned int c;           /* utility variable */

    c = b >> 4;
    c = c & 0x0f;
    c = HexToAscii( c );
    ReportBufr[ ReportBufrIndex++ ] = c;
    c = b & 0x0f;
    c = HexToAscii( c );
    ReportBufr[ ReportBufrIndex++ ] = c;
}
/* convert a word (16 bits) of data into the corresponding four HEX characters and put them into the
   report buffer */
void BufrHexWord( unsigned long w )
{
	union ul2b a;
	
	a.ul = w;
	BufrHexByte( a.hi );
	BufrHexByte( a.lo );
}

/* put the ASCII character "C" into the report buffer */
void BufrChar( char c )
{
	ReportBufr[ ReportBufrIndex++ ] = c; /* 1 char */
}

/* prepare a report.  Reports are sent in response to the ENQUIRY host command.
   There are currently two types of reports which can be sent:
   1.) report zero -- contains encoder count which corresponds to the most recent rotor sync pulse.
       Note that this report is sent at the first opportunity (i.e. first ENQUIRY command received
       after the sync pulse. The report is sent once and then cancelled.
   2.) report one  -- read and send the current encoder count.
       Note that this report is sent when there is no rotor sync pulse report waiting to be sent.

   When the ENQUIRY command is received, send the rotor sync report (if one is waiting to be sent).
   If no rotor sync report is waiting, read the current encoder count and send it to the host PC. */


unsigned char latchRD()

{

       PORTC.RD=0;
       NOP();
       NOP();
       unsigned char read_byte= PORTB;
       NOP();
       NOP();
       PORTC.RD=1;
       return read_byte;

}



void PrepareReport( void )
{
	struct b4 Count;

	ReportBufrIndex = 0; /* set index to zero to start the report */
	/* send any saved sync counts as the first priority -- sending the older saved sync count
	   first (if it exists), etc.  If there are no saved sync counts, then send the current
	   (position) encoder count */
	if ( flags.HAS_SYNC_CNT2 == TRUE ) /* if a sync count is saved in #2, send it */
	{
		INTCON.GIE = FALSE;  /* disable interrupts using global interrupt enable */
		Count.hhb = SavedSyncCount2.hhb;
		Count.hmb = SavedSyncCount2.hmb;
		Count.lmb = SavedSyncCount2.lmb;
		Count.llb = SavedSyncCount2.llb;
		flags.HAS_SYNC_CNT2 = FALSE;
		INTCON.GIE = TRUE;  /* re-enable interrupts using global interrupt enable */
		BufrChar( '#' ); /* start character for "sync count" reports */
	}
	else
	{
		if ( flags.HAS_SYNC_CNT1 == TRUE ) /* if a sync count is saved in #1, send it */
		{
			INTCON.GIE = FALSE;  /* disable interrupts using global interrupt enable */
			Count.hhb = SavedSyncCount1.hhb;
			Count.hmb = SavedSyncCount1.hmb;
			Count.lmb = SavedSyncCount1.lmb;
			Count.llb = SavedSyncCount1.llb;
			flags.HAS_SYNC_CNT1 = FALSE;
			INTCON.GIE = TRUE;  /* re-enable interrupts using global interrupt enable */
			BufrChar( '#' ); /* start character for "sync count" reports */
		}
		else /* have no saved sync counts --- read and send the current encoder count (i.e. the rotor position) */
		{
			PORTC.CS  = 0;
			PORTC.RD  = 1;
			PORTC.CD  = 1;


			PORTB.RB7 = 0;
			PORTB.RB6 = 0;
			PORTB.RB5 = 0;
			PORTB.RB4 = 0;
			PORTB.RB3 = 0;
			PORTB.RB2 = 0;
			PORTB.RB1 = 1;
			PORTB.RB0 = 1;
			PORTC.CS  = 1;

			INTCON.GIE = FALSE;  /* disable interrupts using global interrupt enable */
			/* read the current encoder count into Count */
			TRISB = ALL_INPUT;  /* change the port B bits to be all input bits */
			PORTC.ND = 0;
			PORTC.RD = 1;
			PORTC.WR = 1;
			PORTC.CS = 0;/* enable the output of the encoder -- this also "latches" the encoder count */
                        unsigned char read_byte;
                        read_byte = latchRD();
			Count.hhb = read_byte;  /* read MSB of the counter */;
                        NOP();
                        NOP();
                        read_byte = latchRD();
			Count.hmb = read_byte;  /* read high middle byte of the counter */
                        NOP();
                        NOP();
                        read_byte =latchRD();
			Count.lmb = read_byte;
		        NOP();
                        NOP();
	/* read low middle byte of the counter */
                        read_byte = latchRD();
			Count.llb = PORTB;  /* read LSB of the counter */
			PORTC.CS = 1;    /* disable the output of the encoder -- and "un-latch" the encoder count */
			INTCON.GIE = TRUE;  /* re-enable interrupts using global interrupt enable */
			TRISB = ALL_OUTPUT; /* change the port B bits to be all output bits again */
			PORTB = 0;          /* and all of the output bits are programmed low */
			/* prepare the "current encoder count" report */
			BufrChar( '*' );  /* start character for "encoder count" reports */
		}
	}

	BufrHexByte( Count.hhb ); /* MSB of the count */
	BufrHexByte( Count.hmb );
	BufrHexByte( Count.lmb );
	BufrHexByte( 0x00 ); /* LSB of the count */
	/* put the two "end characters" into the report */
	BufrChar( ASCCR ); /* 1 char -- carraige return */
	BufrChar( ASCLF ); /* 1 char -- line feed */
	BufrChar( 0 );     /* terminate the print report string (this char is not sent) */
	ReportBufrIndex = 0; /* set index to zero -- used for sending the report */
	flags.REPORT_SVC = TRUE; // cause the report to start being sent
}

void ReportService( void )
{
	/* test for the end of the report */
	if ( ReportBufr[ ReportBufrIndex ] == 0 )
	{
		flags.REPORT_SVC = FALSE; /* end of report, clear this flag */
		ReportBufrIndex = 0;      /* effectively clears the report buffer */
		return; /* then return -- don't send anything more */
	}
	if ( TransmitStatusSci( ) == TRUE ) TransmitCharSci( ReportBufr[ ReportBufrIndex++ ] );
}

void main( void )
{
	SysInit();             /* initialize the system to start operation */
        INT7166();

	while( 1 )   /* "Do Forever" */
	{
		/* this pin will show a fairly high speed (frequency may vary at times) square wave output
		   that serves as the "MCU Main Loop activity signal" */
		 /* toggle this pin (MCU pin 16) to show MCU main loop activity */
		/* if a report being send is not completed */
		if ( flags.REPORT_SVC == TRUE ) ReportService();
		/* save the sync counts for later transmission */
		if ( flags.HAS_SYNC_CNT == TRUE ) /* a new sync count was obtained */
		{
			flags.HAS_SYNC_CNT = FALSE;
			if ( flags.HAS_SYNC_CNT1 == TRUE ) /* a value is saved in #1, which has not yet been sent to the host */
			{
				/* save the "saved and un-sent" sync count #1 to sync count #2 */
				/* note: this might over-write a saved and un-sent sync count #2 -- but this is no problem */
				SavedSyncCount2.hhb = SavedSyncCount1.hhb;
				SavedSyncCount2.hmb = SavedSyncCount1.hmb;
				SavedSyncCount2.lmb = SavedSyncCount1.lmb;
				SavedSyncCount2.llb = SavedSyncCount1.llb;
				flags.HAS_SYNC_CNT2 = TRUE;
			}
			/* save the new sync count to sync count #1 */
			SavedSyncCount1.hhb = NewSyncCount.hhb;
			SavedSyncCount1.hmb = NewSyncCount.hmb;
			SavedSyncCount1.lmb = NewSyncCount.lmb;
			SavedSyncCount1.llb = NewSyncCount.llb;
			flags.HAS_SYNC_CNT1 = TRUE;
		}
		/* process any commands received from the host computer */
		if ( ReceiveStatusSci() == TRUE ) /* something received from the host computer? */
		{
			CmdChar = ReceiveCharSci(); /* get what was received */
			switch( CmdChar )
			{
				case ENQUIRY :	    /* the command character was the enquiry command */
				PrepareReport();
				break;
				                    
				case SEND_SIGNON :  /* the command character was to send the signon message */
				SendSignonMsgSci();
				break;
				
				case REPORT_RESET : /* the command character was to report if a reset occurred */
				if ( flags.RESET_OCCURRED == TRUE )
				{
					TransmitCharWaitSci( '1' );
					flags.RESET_OCCURRED = FALSE;
				}
				else TransmitCharWaitSci( '0' );
				break;
				
				case COLD_START :
				INTCON.GIE = FALSE; /* disable interrupts using global interrupt enable */
#if USE_WDT == TRUE
				SLEEP(); /* force a WDT reset */
#else
				main();
#endif
				break;
				
				case WARM_START :
				INTCON.GIE = FALSE; /* disable interrupts using global interrupt enable */
				main();
				break;
				
				case IDENTIFY_VER : /* HBBS host command to identify the firmware version */
				TransmitCharWaitSci( MY_VERSION );
				break;
				
				case IDENTIFY_DEV :  /* HBBS host command to identify this device */
				TransmitCharWaitSci( MY_IDENTITY );
				break;
				
				default :           /* anything else is an invalid command and should be ignored */
				break;
			}
		}
#if USE_WDT == TRUE
		if ( flags.TIMER1_OVERFLOW == TRUE )
		{
			flags.TIMER1_OVERFLOW = FALSE;
			CLRWDT();
		}
#endif
	}
}
