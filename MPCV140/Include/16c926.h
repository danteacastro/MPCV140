#ifndef __16C926_H
#define __16C926_H
/*
        MPC Code Development System
        Header file for PIC16C926

                        16C926.H

        (c) Copyright 1996   Byte Craft Limited
        421 King St.N., Waterloo, ON, Canada, N2J 4E4

        Dwayne Genus

V1.00  DG June 28, 2001   Initial version
V1.01  DG Sept 05, 2001   changed  "#pragma memory ROM [MAXROM - 0x0D]  @ 0x0D" to 
                          "#pragma memory ROM [MAXROM - 0x0C]  @ 0x0C"
                          
                          changed "#pragma vector __INT   @ 0x000D"
                          to "#pragma vector __INT   @ 0x000B"

*/

// Processor core
#pragma has PIC14;
#pragma has NOBANK707F;

// Processor type
#pragma has PIC16C926;

// Reset and Interrupt vectors
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x000B;
 
/*Data Memory*/
#ifdef NOLONG  /*no 16 bit variables used*/
/*      bank0 goes from 0x20 to 0x7F
 *      3 bytes of unbanked ram and 5 bytes of banked ram
 *      are reserved for the compiler */
#define B0START (0x20+5)
#define NOBANKSIZE (0x10-3)
#else   /* Normal case */
/*      bank0 goes from 0x20 to 0x7F
 *      all 7 bytes of unbanked ram and 9 bytes of banked ram
 *      are reserved for the compiler */
#define B0START (0x20+9)
#define NOBANKSIZE (0x10-7)
#endif /* NOLONG */

#define B1START 0xA0
#define B0SIZE  0x70-B0START
#define B1SIZE  0xF0-B1START
#define B2START 0x120
#define B2SIZE  0x170-B2START
#define B3START 0x1A0
#define B3SIZE  0x1F0-B3START
#define NOBANKSTART 0x70,0xF0,0x170,0x1F0

#pragma memory RAM register [NOBANKSIZE] @ NOBANKSTART;
#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;
#pragma memory RAM bank2 [B2SIZE] @ B2START;
#pragma memory RAM bank3 [B3SIZE] @ B3START;

/*
BANK0 U=unbanked B=banked
 0x20                     0x7F
 |                        |
 |                   0x70 |
 |                   |    |
 v                   v    v
|BBBBBBBBBBBBBBBBBBBBUUUUUU|
|<>------------------<-->| 
 ^-- temp_WImage     ^-- temp_WREG           
     temp_STATUS         __WImage                
     temp_FSRImage       __FSRImage              
     temp_FSR            __longIX (2 bytes)      
     temp_PCLATH         __longAC (2 bytes)      
     temp_longIX (2 bytes)
     temp_longAC (2 bytes)
*/
    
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

#define MAXROM  0x2000   // Total program memory space ( 8K words)

// Working (W) register
registerw  WREG;

// Special-purpose Registers, Bank 0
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
#pragma portrw ADRESH   @ 0x1E;
#pragma portrw ADCON0   @ 0x1F;

// Special-purpose Registers, Bank 1
#pragma portrw OPTION   @ 0x81,0x181;
#pragma portrw TRISA    @ 0x85;
#pragma portrw TRISB    @ 0x86,0x186;
#pragma portrw TRISC    @ 0x87;
#pragma portrw TRISD    @ 0x88;
#pragma portrw TRISE    @ 0x89;
#pragma portrw PIE1     @ 0x8C;
#pragma portrw PCON     @ 0x8E;
#pragma portrw PR2      @ 0x92;
#pragma portrw SSPADD   @ 0x93;
#pragma portrw SSPSTAT  @ 0x94;
#pragma portrw ADRESL   @ 0x9E;
#pragma portrw ADCON1   @ 0x9F;

// Special-purpose registers, Bank 2
#pragma portrw PORTF    @ 0x107;
#pragma portrw PORTG    @ 0x108;
#pragma portrw LCDSE    @ 0x10D;
#pragma portrw LCDPS    @ 0x10E;
#pragma portrw LCDCON   @ 0x10F;
#pragma portrw LCDD00   @ 0x110;
#pragma portrw LCDD01   @ 0x111;
#pragma portrw LCDD02   @ 0x112;
#pragma portrw LCDD03   @ 0x113;
#pragma portrw LCDD04   @ 0x114;
#pragma portrw LCDD05   @ 0x115;
#pragma portrw LCDD06   @ 0x116;
#pragma portrw LCDD07   @ 0x117;
#pragma portrw LCDD08   @ 0x118;
#pragma portrw LCDD09   @ 0x119;
#pragma portrw LCDD10   @ 0x11A;
#pragma portrw LCDD11   @ 0x11B;
#pragma portrw LCDD12   @ 0x11C;
#pragma portrw LCDD13   @ 0x11D;
#pragma portrw LCDD14   @ 0x11E;
#pragma portrw LCDD15   @ 0x11F;

// Special-purpose registers, Bank 3
#pragma portrw TRISF    @ 0x187;
#pragma portrw TRISG    @ 0x188;

// STATUS register bits
#define C       0
#define DC      1
#define Z       2
#define PD_     3
#define TO_     4
#define RP0     5
#define RP1     6
#define IRP     7

// PORTA register bits (only special pins)
#define AN0             0
#define AN1             1
#define AN2             2
#define AN3             3
#define VREF            3
#define T0CKI           4
#define AN4             5
#define SS_             5


// PORTB register bits (only special pins)
#define INT             0

// PORTC register bits (only special pins)
#define T1CKI           0
#define T1OSO           0
#define T1OSI           1
#define CCP1            2
#define SCK             3
#define SCL             3
#define SDI             4
#define SDA             4
#define SD0             5

// PORTD register bits (only special pins)
#define SEG00           0
#define SEG01           1
#define SEG02           2
#define SEG03           3
#define SEG04           4
#define COM3            5
#define SEG29           5
#define COM2            6
#define SEG30           6
#define COM1            7
#define SEG31           7

// PORTE register bits (only special pins)
#define SEG05           0
#define SEG06           1
#define SEG07           2
#define SEG08           3
#define SEG09           4
#define SEG10           5
#define SEG11           6
#define SEG27           7

// PORTF register bits (only special pins)
#define SEG12           0
#define SEG13           1
#define SEG14           2
#define SEG15           3
#define SEG16           4
#define SEG17           5
#define SEG18           6
#define SEG19           7

// PORTG register bits (only special pins)
#define SEG20           0
#define SEG21           1
#define SEG22           2
#define SEG23           3
#define SEG24           4
#define SEG25           5
#define SEG26           6
#define SEG28           7

//INTCON register bits
#define RBIF            0
#define INTF            1
#define TMR0IF          2
#define RBIE            3
#define INTE            4
#define TMR0IE          5
#define PEIE            6
#define GIE             7

// PIR1 register bits
#define TMR1IF          0
#define TMR2IF          1
#define CCP1IF          2
#define SSPIF           3
#define ADIF            6
#define LCDIF           7

// T1CON register bits
#define TMR1ON          0
#define TMR1CS          1
#define T1SYNC          2
#define T1OSCEN         3
#define T1CKPS0         4
#define T1CKPS1         5

// T2CON register bits
#define T2CKPS0         0
#define T2CKPS1         1
#define TMR2ON          2
#define TOUTPS0         3
#define TOUTPS1         4
#define TOUTPS2         5
#define TOUTPS3         6

// SSPCON register bits
#define SSPM0           0
#define SSPM1           1
#define SSPM2           2
#define SSPM3           3
#define CKP             4
#define SSPEN           5
#define SSPOV           6
#define WCOL            7

// CCP1CON register bits
#define CCP1M0          0
#define CCP1M1          1
#define CCP1M2          2
#define CCP1M3          3
#define CCP1Y           4
#define CCP1X           5

// ADCON0 register bits
#define ADON            0
#define GO              2
#define DONE_           2
#define CHS0            3
#define CHS1            4
#define CHS2            5
#define ADCS0           6
#define ADCS1           7

// OPTION register bits
#define PS0             0
#define PS1             1
#define PS2             2
#define PSA             3
#define T0SE            4
#define T0CS            5
#define INTEDG          6
#define RBPU_           7

// PIE1 register bits
#define TMR1IE          0
#define TMR2IE          1
#define CCP1IE          2
#define SSPIE           3
#define ADIE            6
#define LCDIE           7

// PCON register bits
#define BOR_            0
#define POR_            1               // For compatibility

// SSPSTAT register bits
#define BF              0
#define UA              1
#define R               2
#define W_              2
#define RW_             2
#define S               3
#define P               4
#define DA_             5
#define D               5
#define A_              5
#define CKE             6
#define SMP             7

// ADCON1 register bits
#define PCFG0           0
#define PCFG1           1
#define PCFG2           2
#define PCFG3           3
#define ADFM            7

// LCDCON register bits
#define LMUX0           0
#define LMUX1           1
#define CS0             2
#define CS1             3
#define BIAS            4
#define WERR            5
#define SLPEN           6
#define LCDEN           7

// LCDPS register bits
#define LP0             0
#define LP1             1
#define LP2             2
#define LP3             3

// LCDSE register bits
#define SE0             0
#define SE5             1
#define SE9             2
#define SE12            3
#define SE16            4
#define SE20            5
#define SE27            6
#define SE29            7

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

// Save context when handling interrupts
#asm
     org  4
     movwf  temp_WREG     ;goes to 0x7F             0004h
     swapf  STATUS,W      ;                         0005h
     clrf   STATUS        ;                         0006h
     movwf  temp_STATUS   ;Save STATUS              0007h
     movf   PCLATH, W     ;                         0008h
     movwf  temp_PCLATH   ;Save PCLATH              0009h
     clrf   PCLATH        ;Clear PCLATH             000ah
#endasm
     
#pragma memory ROM [MAXROM - 0x0C] @ 0x0C;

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

#endif
