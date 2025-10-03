#ifndef __16C746_H
#define __16C746_H
/*
 * MPC Code Development System
 * Header file for Microchip PIC16C746      
 *      16C746.H
 * These code may be adapted for any purpose when
 * used with the MPC Code Development system.  No
 * warranty is implied or given as to their usability
 * for any purpose.
 *
 * (c) Copyright 2000 Byte Craft Limited
 * 421 King St.N., Waterloo, ON, Canada, N2J 4E4
 *
 * V1.00 08/00 Initial Version
 * 
 * V1.01 DG 11/01 
 * removed all references to ICD since addresses 0x1EB-0x1EF required for ICD are not available for this part
   These references include: #ifndef __ICD__
                             #else /* __ICD__ */
                             #pragma vector __RESET @ 0x0001;
                             #endif /* __ICD__ */
   and 
                             #ifdef __ICD__
                             #pragma __CONFIG @ 0x0000 = 0; /* put a NOP at 0x0000 */
                             #endif /* __ICD__ */   
                                
 * removed access to RAM usb_ram. This includes the following lines - #define B3START 0x190 
                                                                    - #define B3SIZE 0x1F0-B3START 
                                                                    - #pragma memory RAM usb_ram [B3SIZE] @ B3START;
 * removed bit 5 SS_ from PORTA register bits does not exist
 * removed bit 3 PGM from PORTB does not exist
 * removed bit 3 in PORTC does not exist 
 * removed bit 4 in PORTC does not exist
 * removed bit 5 in PORTC does not exist 
 * changed __INT vector from 0x000B to 0x0004
 * changed B2START from 0x110 to 0x120
 * changed name of bit 6 in PORTB from PGC to ICSPC
 * changed name of bit 7 in PORTB from PGD to ICSPD
 * changed name of bit 0 in register TRISE from Bit0 to TRISE0 
 * changed name of bit 1 in register TRISE from Bit1 to TRISE1 
 * changed name of bit 2 in register TRISE from Bit2 to TRISE2
 * changed name of bit 4 in CCP1CON register from CCP1Y to DC1B0
 * changed name of bit 5 in CCP1CON register from CCP1Y to DC1B1
 * changed name of bit 4 in CCP1CON register from CCP1Y to DC2B0
 * changed name of bit 5 in CCP1CON register from CCP1Y to DC2B1

 */

/* Processor core */
#pragma has PIC14;
#pragma has PIC16C765;

/* Reset and Interrupt vectors */
#pragma vector __RESET @ 0x0000;
#pragma vector __INT   @ 0x0004; 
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
#define B2START 0x120  
#define B0SIZE 0x70-B0START
#define B1SIZE 0xF0-B1START
#define B2SIZE 0x170-B2START
#define NOBANKSTART 0x70,0xF0,0x170,0x1F0
#pragma memory RAM register [NOBANKSIZE] @ NOBANKSTART;

#pragma memory RAM bank0 [B0SIZE] @ B0START;
#pragma memory RAM bank1 [B1SIZE] @ B1START;
#pragma memory RAM bank2 [B2SIZE] @ B2START;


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

#define ROM_SIZE  0x2000     /* Total program memory space ( 8K words) */
#define MAXROM    0x2000     /* Total program memory space ( 8K words) */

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
#pragma portrw ADRES    @ 0x1E;
#pragma portrw ADRESH   @ 0x1E;
#pragma portrw ADCON0   @ 0x1F;

#pragma portrw OPTION   @ 0x81,0x181;
#pragma portrw TRISA    @ 0x85;
#pragma portrw TRISB    @ 0x86,0x186;
#pragma portrw TRISC    @ 0x87;
#pragma portrw TRISD    @ 0x88;
#pragma portrw TRISE    @ 0x89;
#pragma portrw PIE1     @ 0x8C;
#pragma portrw PIE2     @ 0x8D;
#pragma portrw PCON     @ 0x8E;
#pragma portrw PR2      @ 0x92;
#pragma portrw TXSTA    @ 0x98; /* transmit status and control register */
#define TX9D 0 /* 9th bit of transmit data (can be parity) */
#define TRMT 1 /* transmit shift register status bit */
#define BRGH 2 /* high baud rate select bit */
#define SYNC 4 /* USART mode select bit */
#define TXEN 5 /* transmit enable bit */
#define TX9  6 /* 9-bit transmit enable */
#define CSRC 7 /* clock source select bit */
#pragma portrw SPBRG    @ 0x99;
#pragma portrw ADCON1   @ 0x9F;

#pragma portrw UIR     @ 0x190;
#pragma portrw UIE     @ 0x191;
#define STALL 5
#define UIDLE 4
#define TOK_DNE 3
#define ACTIVITY 2
#define UERR 1
#define USB_RST 0
#pragma portrw UEIR    @ 0x192;
#pragma portrw UEIE    @ 0x193;
#define BTS_ERR 7
#define OWN_ERR 6
#define WRT_ERR 5
#define BTO_ERR 4
#define DFN8    3
#define CRC16   2
#define CRC5    1
#define PID_ERR 0
#pragma portrw USTAT   @ 0x194;
#define ENDP1 4
#define ENDP0 3
#define IN    2
#pragma portrw UCTRL   @ 0x195;
#define SEO 5
#define PKT_DIS 4
#define DEV_ATT 3
#define RESUME 2
#define SUSPND 1
#pragma portrw UADDR   @ 0x196;
#define ADDR6 6
#define ADDR5 5
#define ADDR4 4
#define ADDR3 3
#define ADDR2 2
#define ADDR1 1
#define ADDR0 0
#pragma portrw USWSTAT @ 0x197;
#define SWSTAT7 7
#define SWSTAT6 6
#define SWSTAT5 5
#define SWSTAT4 4
#define SWSTAT3 3  
#define SWSTAT2 2
#define SWSTAT1 1
#define SWSTAT0 0
#pragma portrw UEP0    @ 0x198;
#pragma portrw UEP1    @ 0x199;
#pragma portrw UEP2    @ 0x19A;
#define EP_CTL_DIS 3
#define EP_OUT_EN  2
#define EP_IN_EN   1
#define EP_STALL   0

#pragma portrw BD0dST @ 0x1A0;    
#pragma portrw BD1dST @ 0x1A4;
#pragma portrw BD2dST @ 0x1A8;
#pragma portrw BD3dST @ 0x1AC;
#pragma portrw BD4dST @ 0x1B0;
#pragma portrw BD5dST @ 0x1B4;
#define PID0    2
#define BSTALL  2 // Write only
#define PID1    3
#define DTS     3 // Write only
#define PID2    4
#define PID3    5
#define DATA0_1 6
#define UOWN    7 


#pragma portrw BD0dBC @ 0x1A1;    
#pragma portrw BD1dBC @ 0x1A5; 
#pragma portrw BD2dBC @ 0x1A9;
#pragma portrw BD3dBC @ 0x1AD;
#pragma portrw BD4dBC @ 0x1B1;
#pragma portrw BD5dBC @ 0x1B5;
#define BC0 0
#define BC1 1
#define BC2 2
#define BC3 3

#pragma portrw BD0dAL @ 0x1A2;    
#pragma portrw BD1dAL @ 0x1A6;
#pragma portrw BD2dAL @ 0x1AA;
#pragma portrw BD3dAL @ 0x1AE;
#pragma portrw BD4dAL @ 0x1B2;
#pragma portrw BD5dAL @ 0x1B6;
#define BA0 0
#define BA1 1
#define BA2 2
#define BA3 3
#define BA4 4
#define BA5 5
#define BA6 6
#define BA7 7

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

/* PORTA register bits (only special pins) */
#define AN0     0 // Bi-directional I/O, A/D Input
#define RA0     0
#define AN1     1 // Bi-directional I/O, A/D Input
#define RA1     1
#define AN2     2 // Bi-directional I/O, A/D Input
#define RA2     2
#define AN3     3 // Bi-directional I/O, A/D Input, A/D Positve Ref
#define RA3     3
#define VREF    3
#define T0CKI   4 // Bi-directional I/O,Timer 0 Clock Input
#define RA4     4
#define RA5     5 // Bi-directional I/O, A/D Input
#define AN4     5


/* PORTB register bits (only special pins) */
#define INT     0 // Bi-directional I/O, Interrupt
#define RB0     0
#define RB1     1 // Bi-directional I/O
#define RB2     2 // Bi-directional I/O
#define RB3     3 // Bi-directional I/O

#define RB4     4 // Bi-directional I/O with Interrupt-on-Change
#define RB5     5 // Bi-directional I/O with Interrupt-on-Change
#define RB6     6 // Bi-directional I/O with Interrupt-on-Change
#define ICSPC   6 // In-Circuit Serial Programming Clock Input 
#define RB7     7 // Bi-directional I/O with Interrupt-on-Change
#define ICSPD   7 // In-Circuit Serial Programming Data I/O 


/* PORTC register bits (only special pins) */
#define T1CKI   0 // T1 Clock Input 
#define T1OS0   0 // T1 Oscillator Output
#define RC0     0 // Bi-directional I/O
#define T1OS1   1 // T1 Oscillator Input
#define CCP2    1 // Capture In/Compare Out/PWM Out2
#define RC1     1 // Bi-directional I/O
#define CCP1    2 // Capture In/Compare Out/PWM Out 1
#define RC2     2 // Bi-directional I/O
#define TX      6 // USART Async Transmit
#define CK      6 // USART Master Out/Slave in Clock
#define RC6     6 // Bi-directional I/O
#define RX      7 // USART Async Receive
#define DT      7 // USART Data I/O
#define RC7     7 // Bi-directional I/O

/* PORTD register bits */
#define RD0     0 // Bi-directional I/O
#define PSP0    0 // Parallel Slave Port Data Input
#define RD1     1 // Bi-directional I/O
#define PSP1    1 // Parallel Slave Port Data Input
#define RD2     2 // Bi-directional I/O
#define PSP2    2 // Parallel Slave Port Data Input
#define RD3     3 // Bi-directional I/O
#define PSP3    3 // Parallel Slave Port Data Input
#define RD4     4 // Bi-directional I/O
#define PSP4    4 // Parallel Slave Port Data Input
#define RD5     5 // Bi-directional I/O
#define PSP5    5 // Parallel Slave Port Data Input
#define RD6     6 // Bi-directional I/O
#define PSP6    6 // Parallel Slave Port Data Input
#define RD7     7 // Bi-directional I/O
#define PSP7    7 // Parallel Slave Port Data Input

/* PORTE register bits */
#define RE0     0 // Bi-directional I/O
#define RD_     0 // Parallel Slave Port Control Input
#define AN5     0 // A/D Input
#define RE1     1 // Bi-directional I/O
#define WR_     1 // Parallel Slave Port Control Input  
#define AN6     1 // A/D Input
#define RE2     2 // Bi-directional I/O
#define CS_     2 // Parallel Slave Port Data Input
#define AN7     2 // A/D Input

/* TRISE register bits */
#define TRISE0  0 // Direction Control bit for pin RE0/RD_/AN5 
#define TRISE1  1 // Direction Control bit for pin RE1/WR_/AN6 
#define TRISE2  2 // Direction Control bit for pin RE2/CS_/AN7 
#define PSPMODE 4 // Parallel Slave Port Mode Select bit
#define IBOV    5 // Input Buffer Overflow Detect bit
#define OBF     6 // Output Buffer Full Status bit
#define IBF     7 // Input Buffer Full Status bit

/* EECON1 register bits */
#define EERD    0
#define EEWR    1
#define WREN    2
#define WRERR   3
#define EEPGD   7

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
#define RXIF    5 /* old name */
#define ADIF    6
#define PSPIF   7

/* PIR2 register bits */
#define CCP2IF  0
#define BCLIF   3
#define EEIF    4

/* T1CON register bits */
#define TMR1ON  0 // Timer1 on bit
#define TMR1CS  1 // Timer1 Clock Source Select bit
#define T1SYNC_ 2 // Timer1 External Clock Input Synchronization Control bit
#define T1OSCEN 3 // Timer1 Oscillator Enable Control bit
#define T1CKPS0 4 // Timer1 Input Clock Prescale Select bit
#define T1CKPS1 5 // Timer1 Input Clock Prescale Select bit

/* T2CON register bits */
#define T2CKPS0 0 // Timer2 Clock Prescale Select bit
#define T2CKPS1 1 // Timer2 Clock Prescale Select bit
#define TMR2ON  2 // Timer2 On bit
#define TOUTPS0 3 // Timer2 Output PostScale Select bit
#define TOUTPS1 4 // Timer2 Output PostScale Select bit
#define TOUTPS2 5 // Timer2 Output PostScale Select bit
#define TOUTPS3 6 // Timer2 Output PostScale Select bit

/* SSPCON register bits */
#define SSPM0   0
#define SSPM1   1
#define SSPM2   2
#define SSPM3   3
#define CKP     4
#define SSPEN   5
#define SSPOV   6
#define WCOL    7

/* SSPCON2 register bits */
#define SEN     0
#define RSEN    1
#define PEN     2
#define RCEN    3
#define ACKEN   4
#define ACKDT   5
#define ACKSTAT 6
#define GCEN    7

/* CCP1CON Bits   -> (d)(d) */
#define CCP1M0  0 // CCP1 Mode Select bit 
#define CCP1M1  1 // CCP1 Mode Select bit 
#define CCP1M2  2 // CCP1 Mode Select bit
#define CCP1M3  3 // CCP1 Mode Select bit
#define DC1B0   4 // PWM Least Significant bit 
#define DC1B1   5 // PWM Least Significant bit 

/* CCP2CON register bits */
#define CCP2M0  0 // CCP2 Mode Select bit
#define CCP2M1  1 // CCP2 Mode Select bit
#define CCP2M2  2 // CCP2 Mode Select bit
#define CCP2M3  3 // CCP2 Mode Select bit
#define DC2B0   4 // PWM Least Significant bit 
#define DC2B1   5 // PWM Least Significant bit 


/* ADCON0 register bits */
#define ADON    0 // A/D On bit
#define GO      2 // A/D Conversion Status bit
#define DONE_   2 // A/D Conversion Status bit
#define CHS0    3 // Analog Channel Select bit
#define CHS1    4 // Analog Channel Select bit
#define CHS2    5 // Analog Channel Select bit
#define ADCS0   6 // A/D Conversion Clock Select bits
#define ADCS1   7 // A/D Conversion Clock Select bits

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
#define NOT_BOR 1
#define POR_    1
#define NOT_POR 1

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

/* ADCON1 register bits */
#define PCFG0   0 // A/D Port Configuration Control bit
#define PCFG1   1 // A/D Port Configuration Control bit
#define PCFG2   2 // A/D Port Configuration Control bit

/* RETFIE macro */
#define __RETFIE() #asm ( retfie)

/* Save context when handling interrupts */
#asm
     org  4
     movwf  temp_WREG     ;goes to 0x7F             0004h
     swapf  STATUS,W      ;                         0005h
     clrf   STATUS        ; select RAM bank zero    0006h
     movwf  temp_STATUS   ;Save STATUS              0007h
     movf   PCLATH, W     ;                         0008h
     movwf  temp_PCLATH   ;Save PCLATH              0009h
     clrf   PCLATH        ;Clear PCLATH             000ah
#endasm

#pragma memory ROM [ROM_SIZE - 0x0E]  @ 0x0E;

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
        CLRF  STATUS ;select RAM bank zero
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
        CLRF  STATUS ;select RAM bank zero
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
